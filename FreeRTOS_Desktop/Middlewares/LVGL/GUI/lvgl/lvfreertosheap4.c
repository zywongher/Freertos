/*
 *重写FreeRTOS的Heap4供LVGL使用
 */
//#undef portBYTE_ALIGNMENT
//#define portBYTE_ALIGNMENT  1
//#undef  portBYTE_ALIGNMENT_MASK
//#define  portBYTE_ALIGNMENT_MASK  (0x0000)



#include <stdlib.h>

/* Defining MPU_WRAPPERS_INCLUDED_FROM_API_FILE prevents task.h from redefining
 * all the API functions to use the MPU wrappers.  That should only be done when
 * task.h is included from an application file. */
#define MPU_WRAPPERS_INCLUDED_FROM_API_FILE

#include "FreeRTOS.h"
#include "task.h"
#include "./MALLOC/malloc.h"




#undef MPU_WRAPPERS_INCLUDED_FROM_API_FILE

#if ( configSUPPORT_DYNAMIC_ALLOCATION == 0 )
    #error This file must not be used if configSUPPORT_DYNAMIC_ALLOCATION is 0
#endif

/* Block sizes must not get too small. */
#define heapMINIMUM_BLOCK_SIZE    ( ( size_t ) ( xHeapStructSize << 1 ) )

/* Assumes 8bit bytes! */
#define heapBITS_PER_BYTE         ( ( size_t ) 8 )

/* Allocate the memory for the heap. */
#if ( configAPPLICATION_ALLOCATED_HEAP == 1 )

/* The application writer has already defined the array used for the RTOS
* heap - probably so it can be placed in a special segment or address. */
    extern uint8_t ucHeap[ configTOTAL_HEAP_SIZE ];
#else
    PRIVILEGED_DATA static  uint8_t lv_ucHeap[1*1024] __attribute__((at(0x20000000+82*1024)));
#endif /* configAPPLICATION_ALLOCATED_HEAP */

/* Define the linked list structure.  This is used to link free blocks in order
 * of their memory address. */
typedef struct A_BLOCK_LINK
{
    struct A_BLOCK_LINK * pxNextFreeBlock; /*<< The next free block in the list. */
    size_t xBlockSize;                     /*<< The size of the free block. */
} BlockLink_t;

/*-----------------------------------------------------------*/

/*
 * Inserts a block of memory that is being freed into the correct position in
 * the list of free memory blocks.  The block being freed will be merged with
 * the block in front it and/or the block behind it if the memory blocks are
 * adjacent to each other.
 */
static void prvInsertBlockIntoFreeList( BlockLink_t * pxBlockToInsert ) PRIVILEGED_FUNCTION;

/*
 * Called automatically to setup the required heap structures the first time
 * pvPortMalloc() is called.
 */
static void prvHeapInit( void ) PRIVILEGED_FUNCTION;

/*-----------------------------------------------------------*/

/* The size of the structure placed at the beginning of each allocated memory
 * block must by correctly byte aligned. */
static const size_t xHeapStructSize = ( sizeof( BlockLink_t ) + ( ( size_t ) ( portBYTE_ALIGNMENT - 1 ) ) ) & ~( ( size_t ) portBYTE_ALIGNMENT_MASK );

/* Create a couple of list links to mark the start and end of the list. */
PRIVILEGED_DATA static BlockLink_t xStart, * pxEnd = NULL;

/* Keeps track of the number of calls to allocate and free memory as well as the
 * number of free bytes remaining, but says nothing about fragmentation. */
PRIVILEGED_DATA static size_t xFreeBytesRemaining = 0U;
PRIVILEGED_DATA static size_t xMinimumEverFreeBytesRemaining = 0U;
PRIVILEGED_DATA static size_t xNumberOfSuccessfulAllocations = 0;
PRIVILEGED_DATA static size_t xNumberOfSuccessfulFrees = 0;

/* Gets set to the top bit of an size_t type.  When this bit in the xBlockSize
 * member of an BlockLink_t structure is set then the block belongs to the
 * application.  When the bit is free the block is still part of the free heap
 * space. */
PRIVILEGED_DATA static size_t xBlockAllocatedBit = 0;

/*-----------------------------------------------------------*/

void * lv_pvPortMalloc( size_t xWantedSize )
{
    BlockLink_t * pxBlock, * pxPreviousBlock, * pxNewBlockLink;
    void * pvReturn = NULL;
    if(xWantedSize>40*1024)
    {
        return mymalloc(SRAMEX ,  xWantedSize);
    }
    else
    {
        vTaskSuspendAll();
        {
            /* If this is the first call to malloc then the heap will require
             * initialisation to setup the list of free blocks. */
            if( pxEnd == NULL )
            {
                prvHeapInit();
            }
            else
            {
                mtCOVERAGE_TEST_MARKER();
            }

            /* Check the requested block size is not so large that the top bit is
             * set.  The top bit of the block size member of the BlockLink_t structure
             * is used to determine who owns the block - the application or the
             * kernel, so it must be free. */
            if( ( xWantedSize & xBlockAllocatedBit ) == 0 )
            {
                /* The wanted size must be increased so it can contain a BlockLink_t
                 * structure in addition to the requested amount of bytes. */
                if( ( xWantedSize > 0 ) &&
                    ( ( xWantedSize + xHeapStructSize ) >  xWantedSize ) ) /* Overflow check */
                {
                    xWantedSize += xHeapStructSize;

                    /* Ensure that blocks are always aligned. */
                    if( ( xWantedSize & portBYTE_ALIGNMENT_MASK ) != 0x00 )
                    {
                        /* Byte alignment required. Check for overflow. */
                        if( ( xWantedSize + ( portBYTE_ALIGNMENT - ( xWantedSize & portBYTE_ALIGNMENT_MASK ) ) )
                                > xWantedSize )
                        {
                            xWantedSize += ( portBYTE_ALIGNMENT - ( xWantedSize & portBYTE_ALIGNMENT_MASK ) );
                            configASSERT( ( xWantedSize & portBYTE_ALIGNMENT_MASK ) == 0 );
                        }
                        else
                        {
                            xWantedSize = 0;
                        }
                    }
                    else
                    {
                        mtCOVERAGE_TEST_MARKER();
                    }
                }
                else
                {
                    xWantedSize = 0;
                }

                if( ( xWantedSize > 0 ) && ( xWantedSize <= xFreeBytesRemaining ) )
                {
                    /* Traverse the list from the start (lowest address) block until
                     * one of adequate size is found. */
                    pxPreviousBlock = &xStart;
                    pxBlock = xStart.pxNextFreeBlock;

                    while( ( pxBlock->xBlockSize < xWantedSize ) && ( pxBlock->pxNextFreeBlock != NULL ) )
                    {
                        pxPreviousBlock = pxBlock;
                        pxBlock = pxBlock->pxNextFreeBlock;
                    }

                    /* If the end marker was reached then a block of adequate size
                     * was not found. */
                    if( pxBlock != pxEnd )
                    {
                        /* Return the memory space pointed to - jumping over the
                         * BlockLink_t structure at its start. */
                        pvReturn = ( void * ) ( ( ( uint8_t * ) pxPreviousBlock->pxNextFreeBlock ) + xHeapStructSize );

                        /* This block is being returned for use so must be taken out
                         * of the list of free blocks. */
                        pxPreviousBlock->pxNextFreeBlock = pxBlock->pxNextFreeBlock;

                        /* If the block is larger than required it can be split into
                         * two. */
                        if( ( pxBlock->xBlockSize - xWantedSize ) > heapMINIMUM_BLOCK_SIZE )
                        {
                            /* This block is to be split into two.  Create a new
                             * block following the number of bytes requested. The void
                             * cast is used to prevent byte alignment warnings from the
                             * compiler. */
                            pxNewBlockLink = ( void * ) ( ( ( uint8_t * ) pxBlock ) + xWantedSize );
                            configASSERT( ( ( ( size_t ) pxNewBlockLink ) & portBYTE_ALIGNMENT_MASK ) == 0 );

                            /* Calculate the sizes of two blocks split from the
                             * single block. */
                            pxNewBlockLink->xBlockSize = pxBlock->xBlockSize - xWantedSize;
                            pxBlock->xBlockSize = xWantedSize;

                            /* Insert the new block into the list of free blocks. */
                            prvInsertBlockIntoFreeList( pxNewBlockLink );
                        }
                        else
                        {
                            mtCOVERAGE_TEST_MARKER();
                        }

                        xFreeBytesRemaining -= pxBlock->xBlockSize;

                        if( xFreeBytesRemaining < xMinimumEverFreeBytesRemaining )
                        {
                            xMinimumEverFreeBytesRemaining = xFreeBytesRemaining;
                        }
                        else
                        {
                            mtCOVERAGE_TEST_MARKER();
                        }

                        /* The block is being returned - it is allocated and owned
                         * by the application and has no "next" block. */
                        pxBlock->xBlockSize |= xBlockAllocatedBit;
                        pxBlock->pxNextFreeBlock = NULL;
                        xNumberOfSuccessfulAllocations++;
                    }
                    else
                    {
                        mtCOVERAGE_TEST_MARKER();
                    }
                }
                else
                {
                    mtCOVERAGE_TEST_MARKER();
                }
            }
            else
            {
                mtCOVERAGE_TEST_MARKER();
            }

            traceMALLOC( pvReturn, xWantedSize );
        }
        ( void ) xTaskResumeAll();

        #if ( configUSE_MALLOC_FAILED_HOOK == 1 )
            {
                if( pvReturn == NULL )
                {
                    extern void vApplicationMallocFailedHook( void );
                    vApplicationMallocFailedHook();
                }
                else
                {
                    mtCOVERAGE_TEST_MARKER();
                }
            }
        #endif /* if ( configUSE_MALLOC_FAILED_HOOK == 1 ) */

        configASSERT( ( ( ( size_t ) pvReturn ) & ( size_t ) portBYTE_ALIGNMENT_MASK ) == 0 );
        return pvReturn;
    }
}
/*-----------------------------------------------------------*/

void lv_vPortFree( void * pv )
{
    uint8_t * puc = ( uint8_t * ) pv;
    BlockLink_t * pxLink;
    if(((uint32_t)pv>0x68000000)&&((uint32_t)pv<(0x68000000+802*1024)))
    {
        myfree(SRAMEX,  pv);
    }
    else    
    {
        if( pv != NULL )
        {
            /* The memory being freed will have an BlockLink_t structure immediately
             * before it. */
            puc -= xHeapStructSize;

            /* This casting is to keep the compiler from issuing warnings. */
            pxLink = ( void * ) puc;

            /* Check the block is actually allocated. */
            configASSERT( ( pxLink->xBlockSize & xBlockAllocatedBit ) != 0 );
            configASSERT( pxLink->pxNextFreeBlock == NULL );

            if( ( pxLink->xBlockSize & xBlockAllocatedBit ) != 0 )
            {
                if( pxLink->pxNextFreeBlock == NULL )
                {
                    /* The block is being returned to the heap - it is no longer
                     * allocated. */
                    pxLink->xBlockSize &= ~xBlockAllocatedBit;

                    vTaskSuspendAll();
                    {
                        /* Add this block to the list of free blocks. */
                        xFreeBytesRemaining += pxLink->xBlockSize;
                        traceFREE( pv, pxLink->xBlockSize );
                        prvInsertBlockIntoFreeList( ( ( BlockLink_t * ) pxLink ) );
                        xNumberOfSuccessfulFrees++;
                    }
                    ( void ) xTaskResumeAll();
                }
                else
                {
                    mtCOVERAGE_TEST_MARKER();
                }
            }
            else
            {
                mtCOVERAGE_TEST_MARKER();
            }
        }
    }
}
/*-----------------------------------------------------------*/

size_t lv_xPortGetFreeHeapSize( void )
{
    return xFreeBytesRemaining;
}
/*-----------------------------------------------------------*/

size_t lv_xPortGetMinimumEverFreeHeapSize( void )
{
    return xMinimumEverFreeBytesRemaining;
}
/*-----------------------------------------------------------*/

void lv_vPortInitialiseBlocks( void )
{
    /* This just exists to keep the linker quiet. */
}
/*-----------------------------------------------------------*/

static void prvHeapInit( void ) /* PRIVILEGED_FUNCTION */
{
    BlockLink_t * pxFirstFreeBlock;
    uint8_t * pucAlignedHeap;
    size_t uxAddress;
    size_t xTotalHeapSize = 1*1024;

    /* Ensure the heap starts on a correctly aligned boundary. */
    uxAddress = ( size_t ) lv_ucHeap;

    if( ( uxAddress & portBYTE_ALIGNMENT_MASK ) != 0 )
    {
        uxAddress += ( portBYTE_ALIGNMENT - 1 );
        uxAddress &= ~( ( size_t ) portBYTE_ALIGNMENT_MASK );
        xTotalHeapSize -= uxAddress - ( size_t ) lv_ucHeap;
    }

    pucAlignedHeap = ( uint8_t * ) uxAddress;

    /* xStart is used to hold a pointer to the first item in the list of free
     * blocks.  The void cast is used to prevent compiler warnings. */
    xStart.pxNextFreeBlock = ( void * ) pucAlignedHeap;
    xStart.xBlockSize = ( size_t ) 0;

    /* pxEnd is used to mark the end of the list of free blocks and is inserted
     * at the end of the heap space. */
    uxAddress = ( ( size_t ) pucAlignedHeap ) + xTotalHeapSize;
    uxAddress -= xHeapStructSize;
    uxAddress &= ~( ( size_t ) portBYTE_ALIGNMENT_MASK );
    pxEnd = ( void * ) uxAddress;
    pxEnd->xBlockSize = 0;
    pxEnd->pxNextFreeBlock = NULL;

    /* To start with there is a single free block that is sized to take up the
     * entire heap space, minus the space taken by pxEnd. */
    pxFirstFreeBlock = ( void * ) pucAlignedHeap;
    pxFirstFreeBlock->xBlockSize = uxAddress - ( size_t ) pxFirstFreeBlock;
    pxFirstFreeBlock->pxNextFreeBlock = pxEnd;

    /* Only one block exists - and it covers the entire usable heap space. */
    xMinimumEverFreeBytesRemaining = pxFirstFreeBlock->xBlockSize;
    xFreeBytesRemaining = pxFirstFreeBlock->xBlockSize;

    /* Work out the position of the top bit in a size_t variable. */
    xBlockAllocatedBit = ( ( size_t ) 1 ) << ( ( sizeof( size_t ) * heapBITS_PER_BYTE ) - 1 );
}
/*-----------------------------------------------------------*/

static void prvInsertBlockIntoFreeList( BlockLink_t * pxBlockToInsert ) /* PRIVILEGED_FUNCTION */
{
    BlockLink_t * pxIterator;
    uint8_t * puc;

    /* Iterate through the list until a block is found that has a higher address
     * than the block being inserted. */
    for( pxIterator = &xStart; pxIterator->pxNextFreeBlock < pxBlockToInsert; pxIterator = pxIterator->pxNextFreeBlock )
    {
        /* Nothing to do here, just iterate to the right position. */
    }

    /* Do the block being inserted, and the block it is being inserted after
     * make a contiguous block of memory? */
    puc = ( uint8_t * ) pxIterator;

    if( ( puc + pxIterator->xBlockSize ) == ( uint8_t * ) pxBlockToInsert )
    {
        pxIterator->xBlockSize += pxBlockToInsert->xBlockSize;
        pxBlockToInsert = pxIterator;
    }
    else
    {
        mtCOVERAGE_TEST_MARKER();
    }

    /* Do the block being inserted, and the block it is being inserted before
     * make a contiguous block of memory? */
    puc = ( uint8_t * ) pxBlockToInsert;

    if( ( puc + pxBlockToInsert->xBlockSize ) == ( uint8_t * ) pxIterator->pxNextFreeBlock )
    {
        if( pxIterator->pxNextFreeBlock != pxEnd )
        {
            /* Form one big block from the two blocks. */
            pxBlockToInsert->xBlockSize += pxIterator->pxNextFreeBlock->xBlockSize;
            pxBlockToInsert->pxNextFreeBlock = pxIterator->pxNextFreeBlock->pxNextFreeBlock;
        }
        else
        {
            pxBlockToInsert->pxNextFreeBlock = pxEnd;
        }
    }
    else
    {
        pxBlockToInsert->pxNextFreeBlock = pxIterator->pxNextFreeBlock;
    }

    /* If the block being inserted plugged a gab, so was merged with the block
     * before and the block after, then it's pxNextFreeBlock pointer will have
     * already been set, and should not be set here as that would make it point
     * to itself. */
    if( pxIterator != pxBlockToInsert )
    {
        pxIterator->pxNextFreeBlock = pxBlockToInsert;
    }
    else
    {
        mtCOVERAGE_TEST_MARKER();
    }
}
/*-----------------------------------------------------------*/

void lv_vPortGetHeapStats( HeapStats_t * pxHeapStats )
{
    BlockLink_t * pxBlock;
    size_t xBlocks = 0, xMaxSize = 0, xMinSize = portMAX_DELAY; /* portMAX_DELAY used as a portable way of getting the maximum value. */

    vTaskSuspendAll();
    {
        pxBlock = xStart.pxNextFreeBlock;

        /* pxBlock will be NULL if the heap has not been initialised.  The heap
         * is initialised automatically when the first allocation is made. */
        if( pxBlock != NULL )
        {
            do
            {
                /* Increment the number of blocks and record the largest block seen
                 * so far. */
                xBlocks++;

                if( pxBlock->xBlockSize > xMaxSize )
                {
                    xMaxSize = pxBlock->xBlockSize;
                }

                if( pxBlock->xBlockSize < xMinSize )
                {
                    xMinSize = pxBlock->xBlockSize;
                }

                /* Move to the next block in the chain until the last block is
                 * reached. */
                pxBlock = pxBlock->pxNextFreeBlock;
            } while( pxBlock != pxEnd );
        }
    }
    ( void ) xTaskResumeAll();

    pxHeapStats->xSizeOfLargestFreeBlockInBytes = xMaxSize;
    pxHeapStats->xSizeOfSmallestFreeBlockInBytes = xMinSize;
    pxHeapStats->xNumberOfFreeBlocks = xBlocks;

    taskENTER_CRITICAL();
    {
        pxHeapStats->xAvailableHeapSpaceInBytes = xFreeBytesRemaining;
        pxHeapStats->xNumberOfSuccessfulAllocations = xNumberOfSuccessfulAllocations;
        pxHeapStats->xNumberOfSuccessfulFrees = xNumberOfSuccessfulFrees;
        pxHeapStats->xMinimumEverFreeBytesRemaining = xMinimumEverFreeBytesRemaining;
    }
    taskEXIT_CRITICAL();
}


/**
 * @brief       重新分配内存(外部调用)
 * @param       *ptr : 旧内存首地址
 * @param       size : 要分配的内存大小(字节)
 * @retval      新分配到的内存首地址.
 */
void * lv_pvPortRealloc( void* ptr, size_t size )
{
    uint32_t i=0;
    char*pointer_next; /*下一个地址*/      /*错误定义为uint32_t,用（void*）强转返回了四字节对齐的指针导致内存对齐报错，heap4默认8字节对齐*/
    char*pointer_prv;  /*上一个旧内存地址*/
    pointer_prv= (char*)ptr;
    pointer_next=(char*)lv_pvPortMalloc(size);  /*重新申请内存*/
    
    if(((uint32_t)pointer_prv>0x68000000)&&((uint32_t)pointer_next>0x68000000)) /*上个地址与下一个地址都在外部SRAM*/
    {
        for(i=0;i<size;i++)
        {   
            if(((uint32_t)pointer_prv+i)>(0x68000000+802*1024)||((uint32_t)pointer_next+i)>(0x68000000+802*1024))/*超出动态内存边界就退出内容复制*/
            {
                break;
            }
            pointer_next[i]=pointer_prv[i];/*将旧内存内容赋值到新内存*/
        }
        lv_vPortFree(ptr); /*释放旧内存*/
        
        return (void*)pointer_next;
    }    
    else if(((uint32_t)pointer_prv<0x68000000)&&((uint32_t)pointer_next>0x68000000))    /*上个地址在内部SRAM，下个地址在外部SRAM*/
    {
        for(i=0;i<size;i++)
        {   
            if(((uint32_t)pointer_prv+i)>(0x20000000+82*1024)||((uint32_t)pointer_next+i)>(0x68000000+802*1024))/*超出动态内存边界就退出内容复制*/
            {
                break;
            }
            pointer_next[i]=pointer_prv[i];/*将旧内存内容赋值到新内存*/
        }
        lv_vPortFree(ptr); /*释放旧内存*/
        
        return (void*)pointer_next;
    }
    else if(((uint32_t)pointer_prv<0x20000000+82*1024)&&((uint32_t)pointer_next<0x20000000+82*1024))    /*上个地址与下一个地址都在内部SRAM*/
    {
        for(i=0;i<size;i++)
        {   
            if(((uint32_t)pointer_prv+i)>(0x20000000+82*1024)||((uint32_t)pointer_next+i)>(0x20000000+82*1024))/*超出动态内存边界就退出内容复制*/
            {
                break;
            }
            pointer_next[i]=pointer_prv[i];/*将旧内存内容赋值到新内存*/
        }
        lv_vPortFree(ptr); /*释放旧内存*/
        
        return (void*)pointer_next;
    }
    
}
