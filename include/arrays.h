//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//                                                       _                  //
//                __ _  _ __  _ __  __ _  _   _  ___    | |__               //
//               / _` || '__|| '__|/ _` || | | |/ __|   | '_ \              //
//              | (_| || |   | |  | (_| || |_| |\__ \ _ | | | |             //
//               \__,_||_|   |_|   \__,_| \__, ||___/(_)|_| |_|             //
//                                        |___/                             //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//       Copyright (c) 2010-2026 by S.F.T. Inc. - All rights reserved       //
//  Use, copying, and distribution of this software are licensed according  //
//    to the GPLv2, LGPLv2, or BSD license, as appropriate (see COPYING)    //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////


#ifndef _ARRAYS_H_INCLUDED_
#define _ARRAYS_H_INCLUDED_

#include "platform_helper.h"

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/** \struct tagARRAY_OBJECT
  * \ingroup arrays
  * \copydoc WBArrayObject
**/
/** \typedef WBArrayObject
  * \ingroup arrays
  * \brief Internal structure for Dynamic Array Object
  *
  * \code

  typedef struct tagARRAY_OBJECT
  {
    WB_UINT32 uiRefCount;      // thread-safe reference counter

  uint32_t nSize,            // current array size (total)
           nPreAlloc,        // count of pre-allocated memory in 'nObjectSize' bytes
           nObjectSize;      // size of each object in the array

  uint32_t nAllocSize,       // size of allocated 'pExtend' block in 'nObjectSize' bytes
           nReserved1,       // 1st reserved parameter
           nReserved2,       // 2nd reserved parameter
           nReserved3;       // 3rd reserved parameter

  void *pExtend;             // pointer to extended section - this can be re-alloc'd
  WB_MUTEX *pMutex;                                           // shared mutex resource for synchronization
  void *(* placement_new)(size_t cbSize, void *pMember);      // 'placement new' - like with C++, 'pMember' must be a pointer to the memory block, cbSize is the size of that block
  void (* placement_delete)(void *pMember, void *pObjData);   // 'placement delete' - like with C++, first param is pointer to mem block, 2nd is pointer to 'object of this type'

  uint8_t aData[sizeof(uint64_t)];   // actual data follows
  } WBArrayObject;

  * \endcode
**/
typedef struct tagARRAY_OBJECT
{
  WB_UINT32 uiRefCount;     ///< thread-safe reference counter

  uint32_t nSize,            ///< current array size (total)
           nPreAlloc,        ///< count of pre-allocated memory in 'nObjectSize' bytes
           nObjectSize;      ///< size of each object in the array

  // offset at this point is 16 bytes

  uint32_t nAllocSize,       ///< size of allocated 'pExtend' block in 'nObjectSize' bytes
           nReserved1,       ///< 1st reserved parameter
           nReserved2,       ///< 2nd reserved parameter
           nReserved3;       ///< 3rd reserved parameter

  // offset at this point is 32 bytes

  void *pExtend;             ///< pointer to extended section - this can be re-alloc'd
  WB_MUTEX *pMutex;                                           ///< shared mutex resource for synchronization
  void *(* placement_new)(size_t cbSize, void *pMember);      ///< 'placement new' - like with C++, 'pMember' must be a pointer to the memory block, cbSize is the size of that block
  void (* placement_delete)(void *pMember, void *pObjData);   ///< 'placement delete' - like with C++, first param is pointer to mem block, 2nd is pointer to 'object of this type'

  // offset at this point is 64 bytes (64-bit) or 48 bytes (32-bit)

  uint8_t aData[sizeof(uint64_t)];   ///< actual data follows

  // first section is nPreAlloc pointers
  // next section is (nPreAlloc + 7) / 8 bytes, rounded up to a 64-bit boundary
  // [that makes it (((nPreAlloc + 7) / 8) + 7) / 8) * 8 bytes in length]
  // following this is actual data
} WBArrayObject;

#define ARRAY_OBJECT_DATA_OFFSET ((WB_INT64)((intptr_t)(((WBArrayObject *)0)->aData))) /* should be 32 */

/** \ingroup arrays
  * \brief Dynamic Array Object creator, C language compatible with C++
  *
  * \param nObjectSize The length of memory for each object
  * \param nInitialSize Pre-allocated size of the array (in blocks of 'nObjectSize' bytes)
  * \param placement_new A C++ compatible 'placement new' constructor to initialize each new element with (can be NULL)
  * \param placement_delete A C++ compatible 'placement delete' destructor to free each deleted element with (can be NULL)
  * \param placement_copy A C++ compatible 'placement copy' (i.e. copy operator) - use this to do a proper member copy
  * \param pMutex A pointer to a WB_MUTEX (or NULL), to be used when getting or setting array contents
  * \returns A pointer to the allocated array as a \ref WBArrayObject.  You must call WBArrayRelease() on a non-NULL pointer return.
  *
  * Whenever an element is created, the 'placement_new' will be called (if not NULL).  Afterwards, the object will be copied using memcpy.
  * The default placement_new is a 'memset' to zero.  The default 'placement_delete' does nothing.
  * For objects that are not compatible to doing things this way, you should allocate an array of pointers and manage them separately.
  *
  * Header File:  arrays.h
**/
WBArrayObject * WBArray(int nObjectSize, int nInitialSize,
                        void *(* placement_new)(size_t cbSize, void *pMember),
                        void (* placement_delete)(void *pMember, void *pObjData),
                        void (* placement_copy)(void *pMember, const void *pObjData),
                        WB_MUTEX *pMutex);

/** \ingroup arrays
  * \brief Dynamic Array Object - increase reference count
  *
  * \param pArrayObject A pointer to the \ref WBArrayObject
  *
  * Header File:  arrays.h
**/
void WBArrayAddRef(WBArrayObject *pArrayObj);

/** \ingroup arrays
  * \brief Dynamic Array Object - decrease reference count, destroy if zero
  *
  * \param pArrayObject A pointer to the \ref WBArrayObject
  *
  * Header File:  arrays.h
**/
void WBArrayRelease(WBArrayObject *pArrayObj);

/** \ingroup arrays
  * \brief Dynamic Array Object - get array size
  *
  * \param pArrayObject A pointer to the \ref WBArrayObject
  * \returns The size of the array (current number of entries in it)
  *
  * Header File:  arrays.h
**/
WB_UINT32 WBArrayGetSize(WBArrayObject *pArrayObj);

/** \ingroup arrays
  * \brief Dynamic Array Object - Get element at specified position
  *
  * \param pArrayObject A pointer to the \ref WBArrayObject
  * \param nIndex The index of the desired entry.  '-1' is last, 0 is first.
  * \returns A pointer to the object stored in the array.  The object itself is stored there.  If the object is a pointer, it must be de-referenced accordingly.
  *
  * Header File:  arrays.h
**/
const void * WBArrayGetAt(const WBArrayObject *pArrayObj, int nIndex);

/** \ingroup arrays
  * \brief Dynamic Array Object - Remove an element at specified position
  *
  * \param pArrayObject A pointer to the \ref WBArrayObject
  * \param nIndex The index of the desired entry.  '-1' is last, 0 is first.
  * \param pObject A pointer to the object to be stored.  If the object array consists of an array of pointers, this is the address of the new pointer to add, not the value of the pointer itself.
  *
  * This function will allocate space (as needed) and then do a memcpy into the appropriate 'slot' from pObject, using the size of the element as the # of bytes to copy.
  * If you are adding a pointer to an array of pointers, keep in mind that you must pass the address of the pointer, and not the value of the pointer, as 'pObject'.
  *
  * Whenever an element is overwritten, the 'placement_delete' will be called (if not NULL). on the previous object.
  * The default 'placement_delete' does nothing.\n
  *
  * Header File:  arrays.h
**/
void WBArraySetAt(WBArrayObject *pArrayObj, int nIndex, const void *pData);

/** \ingroup arrays
  * \brief Dynamic Array Object - Get element at specified position
  *
  * \param pArrayObject A pointer to the \ref WBArrayObject
  * \param nIndex The index of the desired entry.  '-1' is last, 0 is first.
  * \param pObject A pointer to the object to be stored.  If the object array consists of an array of pointers, this is the address of the new pointer to add, not the value of the pointer itself.
  *
  * \returns 0 on success, or an error code on error
  *
  * This function will allocate space (as needed) and then do a memcpy into the appropriate 'slot' from pObject, using the size of the element as the # of bytes to copy.
  * If you are adding a pointer to an array of pointers, keep in mind that you must pass the address of the pointer, and not the value of the pointer, as 'pObject'.
  *
  * Whenever an element is created, the 'placement_new' will be called (if not NULL).  Afterwards, the object will be copied using memcpy.
  * The default placement_new is a 'memset' to zero.  The default 'placement_delete' does nothing.
  * For objects that are not compatible to doing things this way, you should allocate an array of pointers and manage them separately.
  *
  * Header File:  arrays.h
**/
int WBArrayInsert(WBArrayObject *pArrayObj, int nIndex, const void *pObject);

/** \ingroup arrays
  * \brief Dynamic Array Object - Remove an element at specified position
  *
  * \param pArrayObject A pointer to the \ref WBArrayObject
  * \param nIndex The index of the desired entry.  '-1' is last, 0 is first.
  * \returns A pointer to a copy of the data that was just removed (This pointer will be different from the one previously located within the array)
  *
  * Whenever an element is removed, the 'placement_delete' will be called (if not NULL).  This function will also return a pointer to a copy of the
  * object as it was AFTER the placement delete operator was called on it.  This memory block is transient and could be overwritten by another call
  * to 'WBArrayRemove()' if another thread is also deleting elements from the array.  In a sense, it is advisory only and probably only useful for
  * debug and single-thread access of the \ref WBArrayObject.
  *
  * Header File:  arrays.h
**/
void * WBArrayRemove(WBArrayObject *pArrayObj, void *pObject, int nIndex);



//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//       ____   _         _     _   _  _    _  _  _  _    _                 //
//      / ___| | |  ___  | |_  | | | || |_ (_)| |(_)| |_ (_)  ___  ___      //
//      \___ \ | | / _ \ | __| | | | || __|| || || || __|| | / _ \/ __|     //
//       ___) || || (_) || |_  | |_| || |_ | || || || |_ | ||  __/\__ \     //
//      |____/ |_| \___/  \__|  \___/  \__||_||_||_| \__||_| \___||___/     //
//                                                                          //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

// THESE ARE LOW-LEVEL UTILITIES USED BY ARRAY FUNCTIONS

/** \ingroup arrays
  * \brief Dynamic Array Slots - Insert an element into a slot at an index
  *
  * A 'slot' is a dynamically sized array with an optional extended section that can be safely re-ordered
  * for insertions and deletes, and so on, provided that there is enough memory.  It handles expansion
  * automatically as efficiently as it can by allocating or re-allocating the 'extend' section.
  *
  * It also implements a bitmap of blovksd currently in use to help facilitate insertions and deletions
  * and re-ordering.  These utilities can be useful for memory sub-allocation.
  *
  * \param pSlot A pointer to the slot.  must be large enough to hold all of the slot data.  May be NULL
  * \param nSize The maximum size of the slot array.
  * \param cbSlotEntry The size of the actual data in the slot
  * \param cbSlot The size of the buffer pointed to by pSlot, in bytes
  * \returns 0 on success, a signed integer < 0 on error, value > 0 if calculating allocation size.
  *
  * Passing a value of NULL for pSlot, with correct values for nSize and cbSlotEntry,
  * calculates the necessary memory size needed for a buffer to contain the slot.
  *
  * Passing correct values for all parameters initializes and verifies sufficient memory spasce for the slot.
  *
  * Header File:  arrays.h
**/
int64_t WBArraySlotInit(void *pSlot, int nSize, size_t cbSlotEntry, size_t cbSlot);

void *WBArraySlotGetDataPtr(void *pSlot, int nSize, size_t cbSlot); // data pointer, element zero

void *WBArraySlotGetEntryPtr(void *pSlot, int nSize, int nIndex, size_t cbSlot); // data pointer, nIndex'th element

/** \ingroup arrays
  * \brief Dynamic Array Slots - Insert an element into a slot at an index
  *
  * \param pSlot A pointer to the variable length primary slot structure
  * \param nSlotCount The number of elements in the primary slot structure
  * \param ppExtend A pointer to a variable containing the 'extend' slot section pointer.  It can be overwwritten if re-allocated
  * \param pnExtendCount A pointer to a variable containing the total number of slots in the 'extend' section
  * \param pcbExtend A pointer to a variable containing the correct size (in bytwes) of the extend section
  * \param nIndex The index of the desired entry.  '-1' is last, 0 is first.
  * \param cbSlotEntry The size of the slot data pointed to by pPointer.  this must remain consistent.
  * \returns A pointer to the slot into which the data is to be copied, or NULL if not possible
  *
  * Call this function to get a pointer to an open slot such that the element is 'inserted' at the point
  * defined by nIndex.  Space will be allocated for it as needed. The caller must correctly initialize
  * and copy data into the slot.  WBArraySlotInsert() will pre-initialioze it to zero to avoid accidental
  * data re-use.
  *
  * Header File:  arrays.h
**/
void * WBArraySlotInsert(void *pSlot, int nSlotCount,
                         void **ppExtend, int *pnExtendCount, size_t *pcbExtend,
                         int nIndex, size_t cbSlotEntry);

/** \ingroup arrays
  * \brief Dynamic Array Slots - Remove an element from a slot at an index
  *
  * \param pSlot A pointer to the variable length primary slot structure
  * \param nSlotCount The number of elements in the primary slot structure
  * \param pExtend A pointer to the 'extend' slot section.
  * \param nExtendCount The total number of slots in the 'extend' section
  * \param cbExtend The correct size (in bytes) of the extend section
  * \param nIndex The index of the desired entry. 0 is first, values < 0 are invalid
  * \returns A pointer to the slot into which the data is to be copied, or NULL if not possible
  *
  * Call this function to get a pointer to an open slot such that the element is 'inserted' at the point
  * defined by nIndex.  Space will be allocated for it as needed. The caller must correctly initialize
  * and copy data into the slot.  WBArraySlotInsert() will pre-initialioze it to zero to avoid accidental
  * data re-use.
  *
  * Header File:  arrays.h
**/
void * WBArraySlotRemove(void *pSlot, int nSlotCount,
                         void *pExtend, int nExtendCount, size_t cbExtend,
                         int nIndex);






#ifdef __cplusplus
};
#endif // __cplusplus

#endif // _ARRAYS_H_INCLUDED_
