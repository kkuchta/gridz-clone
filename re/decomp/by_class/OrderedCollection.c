// ==== .__ct__17OrderedCollectionFv @ 10045b30 ====

int * .debug::___ct__17OrderedCollectionFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__14Collection_gdcFv();
  *param_1 = (int)(ppuVar1 + -0x2c4);
  *(undefined2 *)(param_1 + 1) = 3;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[6] = 100;
  param_1[9] = 0;
  return param_1;
}


// ==== .__dt__17OrderedCollectionFv @ 10045bc0 ====

undefined4 * .debug::___dt__17OrderedCollectionFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b18c0;
    if (param_1[7] != 0) {
      FUN_1009d7d0();
    }
    ___dt__14Collection_gdcFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .ICollection__17OrderedCollectionFl @ 10045c70 ====

undefined8 .debug::_ICollection__17OrderedCollectionFl(int param_1,longlong param_2)

{
  int iVar1;
  undefined8 uVar2;
  int iVar3;
  longlong lVar4;
  ulonglong uVar5;
  
  uVar2 = _ICollection__14Collection_gdcFl();
  if ((short)uVar2 == 0) {
    iVar3 = FUN_1009d790(param_2);
    *(int *)(param_1 + 0x1c) = iVar3;
    if (iVar3 == 0) {
      uVar2 = .glue::MemError();
    }
    else {
      iVar3 = (int)param_2;
      uVar2 = 0;
      lVar4 = 0;
      if (0 < iVar3) {
        if (8 < iVar3) {
          uVar5 = (param_2 - 1U & 0xffffffff) >> 3;
          if (0 < iVar3 + -8) {
            do {
              iVar1 = (int)lVar4;
              *(undefined1 *)(*(int *)(param_1 + 0x1c) + iVar1) = 0;
              *(undefined1 *)(*(int *)(param_1 + 0x1c) + iVar1 + 1) = 0;
              lVar4 = lVar4 + 8;
              *(undefined1 *)(*(int *)(param_1 + 0x1c) + iVar1 + 2) = 0;
              *(undefined1 *)(*(int *)(param_1 + 0x1c) + iVar1 + 3) = 0;
              *(undefined1 *)(*(int *)(param_1 + 0x1c) + iVar1 + 4) = 0;
              *(undefined1 *)(*(int *)(param_1 + 0x1c) + iVar1 + 5) = 0;
              *(undefined1 *)(*(int *)(param_1 + 0x1c) + iVar1 + 6) = 0;
              *(undefined1 *)(*(int *)(param_1 + 0x1c) + iVar1 + 7) = 0;
              uVar5 = uVar5 - 1;
            } while (uVar5 != 0);
          }
        }
        param_2 = param_2 - lVar4;
        if ((int)lVar4 < iVar3) {
          do {
            *(undefined1 *)(*(int *)(param_1 + 0x1c) + (int)lVar4) = 0;
            lVar4 = lVar4 + 1;
            param_2 = param_2 + -1;
          } while (param_2 != 0);
        }
      }
      *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(param_1 + 0xc);
    }
  }
  return uVar2;
}


// ==== .SetSortFunction__17OrderedCollectionFPFll_l @ 10045de0 ====

void .debug::_SetSortFunction__17OrderedCollectionFPFll_l(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x20) = param_2;
  return;
}


// ==== .Add__17OrderedCollectionFl @ 10045e30 ====

short .debug::_Add__17OrderedCollectionFl(int param_1,undefined8 param_2)

{
  bool bVar1;
  short unaff_r29;
  ulonglong uVar2;
  int iVar3;
  uint local_4c;
  
  uVar2 = (ulonglong)*(uint *)(param_1 + 0x24);
  if (*(int *)(param_1 + 0x20) != 0) {
    uVar2 = FUN_100a3200(param_2,*(undefined4 *)(param_1 + 0x10));
    if ((longlong)uVar2 < 0) {
      _ErrorTerminate(uVar2,(ulonglong)local_4c - 0xad0);
      return -1;
    }
  }
  bVar1 = false;
  while (iVar3 = (int)uVar2, !bVar1) {
    if (*(char *)(*(int *)(param_1 + 0x1c) + iVar3) == '\0') {
      *(int *)(param_1 + 0x24) = iVar3 + 1;
      bVar1 = true;
      if (*(int *)(param_1 + 0xc) <= iVar3 + 1) {
        *(undefined4 *)(param_1 + 0x24) = 0;
      }
    }
    else {
      uVar2 = uVar2 + 1;
      while (*(int *)(param_1 + 0xc) <= (int)uVar2) {
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
        unaff_r29 = FUN_100a3200(param_1);
        if (unaff_r29 == 0) {
          *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(param_1 + 0xc);
        }
        else {
          bVar1 = true;
          uVar2 = 0xffffffffffffffff;
        }
      }
    }
  }
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
  if ((iVar3 != -1) && (unaff_r29 = FUN_100a3200(param_1,param_2,uVar2), unaff_r29 == 0)) {
    unaff_r29 = (short)uVar2;
  }
  return unaff_r29;
}


// ==== .Expand__17OrderedCollectionFv @ 10045f90 ====

undefined8 .debug::_Expand__17OrderedCollectionFv(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined8 uVar3;
  
  uVar1 = *(undefined4 *)(param_1 + 0xc);
  iVar2 = *(int *)(param_1 + 0x1c);
  uVar3 = _Expand__14Collection_gdcFv();
  if (((short)uVar3 == 0) && (iVar2 != 0)) {
    .glue::BlockMove(iVar2,*(undefined4 *)(param_1 + 0x1c),uVar1);
    FUN_1009d7d0(iVar2);
  }
  return uVar3;
}


// ==== .Clear__17OrderedCollectionFv @ 10046050 ====

void .debug::_Clear__17OrderedCollectionFv(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  for (iVar2 = 0; iVar2 < *(int *)(param_1 + 0xc); iVar2 = iVar2 + 1) {
    *(undefined4 *)(*(int *)(param_1 + 0x14) + iVar1) = 0;
    iVar1 = iVar1 + 4;
    *(undefined1 *)(*(int *)(param_1 + 0x1c) + iVar2) = 0;
  }
  return;
}


// ==== .IsValidIndex__17OrderedCollectionFl @ 100460c0 ====

undefined1 .debug::_IsValidIndex__17OrderedCollectionFl(int param_1,int param_2)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if ((-1 < param_2) && (param_2 < *(int *)(param_1 + 0xc))) {
    uVar1 = *(undefined1 *)(*(int *)(param_1 + 0x1c) + param_2);
  }
  return uVar1;
}


// ==== .Insert__17OrderedCollectionFll @ 10046120 ====

undefined8 .debug::_Insert__17OrderedCollectionFll(void)

{
  .glue::DebugStr(0x100b1911);
  return 0;
}


// ==== .Remove__17OrderedCollectionFl @ 10046190 ====

undefined8 .debug::_Remove__17OrderedCollectionFl(int param_1,longlong param_2)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if ((param_2 < 0) || (*(int *)(param_1 + 0xc) <= (int)param_2)) {
    uVar1 = 0xfffffffffffff7fe;
  }
  else {
    _Replace__14Collection_gdcFll(param_1,0,param_2);
    *(undefined1 *)(*(int *)(param_1 + 0x1c) + (int)param_2) = 0;
  }
  return uVar1;
}


// ==== .Replace__17OrderedCollectionFll @ 10046240 ====

undefined8 .debug::_Replace__17OrderedCollectionFll(int param_1,undefined8 param_2,longlong param_3)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if ((param_3 < 0) || (*(int *)(param_1 + 0xc) <= (int)param_3)) {
    uVar1 = 0xfffffffffffff7fe;
  }
  else {
    _Replace__14Collection_gdcFll();
    *(undefined1 *)(*(int *)(param_1 + 0x1c) + (int)param_3) = 1;
  }
  return uVar1;
}


// ==== .GetCurrentSize__17OrderedCollectionFv @ 100462f0 ====

longlong .debug::_GetCurrentSize__17OrderedCollectionFv(int param_1)

{
  ulonglong uVar1;
  int iVar2;
  longlong lVar3;
  
  uVar1 = (ulonglong)*(uint *)(param_1 + 0xc);
  lVar3 = 0;
  iVar2 = 0;
  if (0 < (int)*(uint *)(param_1 + 0xc)) {
    do {
      if (*(char *)(*(int *)(param_1 + 0x1c) + iVar2) != '\0') {
        lVar3 = lVar3 + 1;
      }
      iVar2 = iVar2 + 1;
      uVar1 = uVar1 - 1;
    } while (uVar1 != 0);
  }
  return lVar3;
}


// ==== .Do__17OrderedCollectionFPFll_sl @ 10046370 ====

undefined8
.debug::_Do__17OrderedCollectionFPFll_sl(int param_1,undefined8 param_2,undefined8 param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 0;
  while( true ) {
    if (*(int *)(param_1 + 0x10) <= iVar2) {
      return 0;
    }
    if ((*(char *)(*(int *)(param_1 + 0x1c) + iVar2) != '\0') &&
       (sVar1 = FUN_100a3200(*(undefined4 *)(*(int *)(param_1 + 0x14) + iVar3),param_3), sVar1 != 0)
       ) break;
    iVar3 = iVar3 + 4;
    iVar2 = iVar2 + 1;
  }
  return 0xffffffffffffffff;
}


// ==== .Find__17OrderedCollectionFPFll_ll @ 10046430 ====

undefined8
.debug::_Find__17OrderedCollectionFPFll_ll(int param_1,undefined8 param_2,undefined8 param_3)

{
  char cVar1;
  longlong lVar2;
  undefined8 uVar3;
  int iVar4;
  
  lVar2 = 0;
  uVar3 = 0;
  iVar4 = 0;
  while( true ) {
    if (*(int *)(param_1 + 0x10) <= (int)lVar2) {
      return uVar3;
    }
    if ((int)uVar3 != 0) break;
    cVar1 = _IsValidIndex__17OrderedCollectionFl(param_1,lVar2);
    if (cVar1 != '\0') {
      uVar3 = FUN_100a3200(*(undefined4 *)(*(int *)(param_1 + 0x14) + iVar4),param_3);
    }
    iVar4 = iVar4 + 4;
    lVar2 = lVar2 + 1;
  }
  return uVar3;
}


// ==== .FindIndex__17OrderedCollectionFPFll_ll @ 10046500 ====

longlong .debug::_FindIndex__17OrderedCollectionFPFll_ll
                   (int param_1,undefined8 param_2,undefined8 param_3)

{
  char cVar2;
  int iVar1;
  longlong lVar3;
  int iVar4;
  
  lVar3 = 0;
  iVar1 = 0;
  iVar4 = 0;
  while (((int)lVar3 < *(int *)(param_1 + 0x10) && (iVar1 == 0))) {
    cVar2 = _IsValidIndex__17OrderedCollectionFl(param_1,lVar3);
    if (cVar2 != '\0') {
      iVar1 = FUN_100a3200(*(undefined4 *)(*(int *)(param_1 + 0x14) + iVar4),param_3);
    }
    iVar4 = iVar4 + 4;
    lVar3 = lVar3 + 1;
  }
  if (iVar1 == 0) {
    lVar3 = -1;
  }
  else {
    lVar3 = lVar3 + -1;
  }
  return lVar3;
}


// ==== .CreateCollection__17OrderedCollectionFPP17OrderedCollectionl @ 100465f0 ====

undefined8
.debug::_CreateCollection__17OrderedCollectionFPP17OrderedCollectionl
          (int *param_1,undefined8 param_2)

{
  ulonglong uVar1;
  undefined8 uVar2;
  uint local_3c;
  
  uVar2 = 0;
  if (*param_1 == 0) {
    uVar1 = FUN_1009c350(0x28);
    if (uVar1 != 0) {
      ___ct__17OrderedCollectionFv();
    }
    *param_1 = (int)uVar1;
    if ((uVar1 & 0xffffffff) == 0) {
      uVar2 = .glue::MemError();
      _ErrorTerminate((short)uVar2,(ulonglong)local_3c - 0xaaa);
    }
    else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      uVar2 = FUN_100a3200(uVar1,param_2);
    }
  }
  return uVar2;
}
