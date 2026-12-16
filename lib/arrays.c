//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//                                                                          //
//                 __ _  _ __  _ __  __ _  _   _  ___     ___               //
//                / _` || '__|| '__|/ _` || | | |/ __|   / __|              //
//               | (_| || |   | |  | (_| || |_| |\__ \ _| (__               //
//                \__,_||_|   |_|   \__,_| \__, ||___/(_)\___|              //
//                                         |___/                            //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//       Copyright (c) 2010-2026 by S.F.T. Inc. - All rights reserved       //
//  Use, copying, and distribution of this software are licensed according  //
//    to the GPLv2, LGPLv2, or BSD license, as appropriate (see COPYING)    //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////


#include <stdlib.h>
#include <memory.h>
#include "platform_helper.h"
#include "arrays.h"

WBArrayObject * WBArray(int nObjectSize, int nInitialSize,
                        void *(* placement_new)(size_t cbSize, void *pMember),
                        void (* placement_delete)(void *pMember, void *pObjData),
                        void (* placement_copy)(void *pMember, const void *pObjData),
                        WB_MUTEX *pMutex)
{
WB_INT64 cbMem;
WBArrayObject *pRval;


  if(nObjectSize <= 0 || nInitialSize <= 0)
    return NULL;

  cbMem = ARRAY_OBJECT_DATA_OFFSET + (WB_INT64)nInitialSize * nObjectSize;

  pRval = (WBArrayObject *)WBAlloc(cbMem);

  if(pRval)
  {
    memset(pRval, 0, cbMem);

    pRval->nSize = 0;
    pRval->nPreAlloc = nInitialSize;
    pRval->nObjectSize = nObjectSize;
    pRval->placement_new = placement_new;
    pRval->placement_delete = placement_delete;
    pRval->pMutex = pMutex;

#if 0      // DO THIS AS ENTRIES ARE ADDED ALONG WITH PLACEMENT COPY
    if(pRval->placement_new)
    {
      int i1;
      for(i1=0; i1 < nInitialSize; i1++)
      {
        pRval->placement_new(nObjectSize,
                             ((uint8_t *)pRval->aData)
                             + i1 * nObjectSize);
      }
    }
#endif // 0
  }

  return pRval;
}

void WBArrayAddRef(WBArrayObject *pArrayObj)
{
  if(pArrayObj)
  {
    WBInterlockedIncrement(&(pArrayObj->uiRefCount));
  }
}

void WBArrayRelease(WBArrayObject *pArrayObj)
{
  if(pArrayObj && pArrayObj->uiRefCount > 0)
  {
    if(!WBInterlockedDecrement(&(pArrayObj->uiRefCount)))
    {
      if(pArrayObj->pMutex)
        WBMutexLock(pArrayObj->pMutex, -1);

      if(pArrayObj->placement_delete )
      {
        int i1, i2,
            nObjectSize = pArrayObj->nObjectSize,
            nSize = pArrayObj->nSize,
            nAllocSize = pArrayObj->nAllocSize,
            nPreAlloc = pArrayObj->nPreAlloc;
        void **ppIdx = (void **)pArrayObj->aData;
        uint64_t *pSlotMask = (uint64_t *)ppIdx + nPreAlloc;
        uint8_t *pData = (uint8_t *)(pSlotMask + (((nPreAlloc + 7) / 8) + 7));

        for(i1=0; i1 < nSize && i1 < nPreAlloc; i1++)
        {
          if(ppIdx[i1])
          {
            pArrayObj->placement_delete(ppIdx[i1], ppIdx[i1]);
          }
        }

        if(nSize > nPreAlloc && pArrayObj->pExtend)
        {
          i1 = nPreAlloc; // make sure
          ppIdx = (void **)pArrayObj->pExtend;
          pSlotMask = (uint64_t *)(ppIdx + nAllocSize);
          pData = (uint8_t *)(pSlotMask + (((nAllocSize + 7) / 8) + 7));

          for(i2=0; i2 < nAllocSize && i1 < nSize; i1++, i2++)
          {
            if(ppIdx[i2])
            {
              pArrayObj->placement_delete(ppIdx[i2], ppIdx[i2]);
            }
          }
        }
      }

      if(pArrayObj->pExtend)
      {
        WBFree(pArrayObj->pExtend);
        pArrayObj->pExtend = NULL;
      }

      pArrayObj->nSize = 0;

      if(pArrayObj->pMutex)
        WBMutexUnlock(pArrayObj->pMutex);

      WBFree(pArrayObj);
    }
  }
}

WB_UINT32 WBArrayGetSize(WBArrayObject *pArrayObj)
{
  if(pArrayObj && pArrayObj->uiRefCount > 0)
  {
   WB_UINT32 rval;

//    if(pArrayObj->pMutex)
//      WBMutexLock(pArrayObj->pMutex, -1);

    rval = pArrayObj->nSize;

//    if(pArrayObj->pMutex)
//      WBMutexUnlock(pArrayObj->pMutex);

    return rval;
  }

  return 0;
}

const void * WBArrayGetAt(const WBArrayObject *pArrayObj, int nIndex)
{
void *pRval = NULL;

  if(pArrayObj && pArrayObj->uiRefCount > 0)
  {
    // use WBArraySlotXXX functions
  }

  return pRval;
}

void WBArraySetAt(WBArrayObject *pArrayObj, int nIndex, const void *pData)
{

}

int WBArrayInsert(WBArrayObject *pArrayObj, int nIndex, const void *pObject)
{
  return -1; // for now
}

void * WBArrayRemove(WBArrayObject *pArrayObj, void *pObject, int nIndex)
{
  return NULL; // for now
}


