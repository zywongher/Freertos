/*
 *重写FreeRTOS的Heap4供LVGL使用
 */

#ifndef __LVFREERTOSHEAP4_H
#define __LVFREERTOSHEAP4_H

#include <stdlib.h>

void * lv_pvPortMalloc( size_t xWantedSize );
void lv_vPortFree( void * pv );
void * lv_pvPortRealloc( void *ptr, size_t size );/*重新分配内存*/

#endif



