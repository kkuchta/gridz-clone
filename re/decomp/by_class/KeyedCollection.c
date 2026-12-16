// ==== .__ct__15KeyedCollectionFv @ 100478c0 ====

undefined4 * .debug::___ct__15KeyedCollectionFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__14Collection_gdcFv();
  *param_1 = ppuVar1 + -600;
  param_1[7] = 0;
  return param_1;
}


// ==== .__dt__15KeyedCollectionFv @ 10047930 ====

undefined4 * .debug::___dt__15KeyedCollectionFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b1a70;
    if (param_1[7] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[7],1);
      param_1[7] = 0;
    }
    ___dt__14Collection_gdcFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .ICollection__15KeyedCollectionFl @ 100479f0 ====

undefined8 .debug::_ICollection__15KeyedCollectionFl(int param_1,undefined8 param_2)

{
  undefined8 uVar1;
  ulonglong uVar2;
  
  uVar1 = _ICollection__14Collection_gdcFl();
  if (((short)uVar1 == 0) && (*(int *)(param_1 + 0x1c) == 0)) {
    uVar2 = FUN_1009c350(0x1c);
    if (uVar2 != 0) {
      ___ct__14Collection_gdcFv();
    }
    *(int *)(param_1 + 0x1c) = (int)uVar2;
    if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar2,param_2);
    }
  }
  return uVar1;
}


// ==== .Add__15KeyedCollectionFl @ 10047ad0 ====

undefined8 .debug::_Add__15KeyedCollectionFl(void)

{
  return 0xffffffffffffffff;
}


// ==== .AddWithKey__15KeyedCollectionFlUl @ 10047b10 ====

undefined8
.debug::_AddWithKey__15KeyedCollectionFlUl(int param_1,undefined8 param_2,undefined8 param_3)

{
  _Add__14Collection_gdcFl();
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x1c),param_3);
  return 0;
}


// ==== .Clear__15KeyedCollectionFv @ 10047ba0 ====

void .debug::_Clear__15KeyedCollectionFv(void)

{
  _Clear__14Collection_gdcFv();
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
  FUN_100a3200();
  return;
}


// ==== .GetFromKey__15KeyedCollectionFUlPl @ 10047c20 ====

undefined8
.debug::_GetFromKey__15KeyedCollectionFUlPl(int param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  uVar2 = 0xffffffffffffffff;
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
  uVar1 = FUN_100a3200(*(undefined4 *)(param_1 + 0x1c),PTR_PTR_100aaaac,param_2);
  if ((int)uVar1 != -1) {
    uVar2 = _Get__14Collection_gdcFlPl(param_1,uVar1,param_3);
  }
  return uVar2;
}


// ==== .Insert__15KeyedCollectionFll @ 10047ce0 ====

undefined8 .debug::_Insert__15KeyedCollectionFll(void)

{
  return 0xffffffffffffffff;
}


// ==== .Remove__15KeyedCollectionFl @ 10047d20 ====

undefined8 .debug::_Remove__15KeyedCollectionFl(int param_1,undefined8 param_2)

{
  _Remove__14Collection_gdcFl();
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x1c),param_2);
  return 0;
}


// ==== .RemoveFromKey__15KeyedCollectionFUl @ 10047db0 ====

undefined8 .debug::_RemoveFromKey__15KeyedCollectionFUl(int param_1,undefined8 param_2)

{
  int iVar1;
  
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
  iVar1 = FUN_100a3200(*(undefined4 *)(param_1 + 0x1c),PTR_PTR_100aaaac,param_2);
  if (iVar1 != -1) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    FUN_100a3200(param_1);
  }
  return 0xffffffffffffffff;
}


// ==== .FindKey__15KeyedCollectionFPFll_ll @ 10047e50 ====

undefined4
.debug::_FindKey__15KeyedCollectionFPFll_ll(int param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  longlong lVar2;
  int iVar3;
  undefined1 local_30 [48];
  
  iVar3 = 0;
  lVar2 = 0;
  iVar1 = 0;
  while( true ) {
    if ((*(int *)(param_1 + 0x10) <= (int)lVar2) || (iVar1 != 0)) break;
    iVar1 = FUN_100a3200(*(undefined4 *)(*(int *)(param_1 + 0x14) + iVar3),param_3);
    iVar3 = iVar3 + 4;
    lVar2 = lVar2 + 1;
  }
  if (iVar1 != 0) {
    _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x1c),lVar2 + -1,local_30);
  }
  return 0;
}


// ==== .CreateCollection__15KeyedCollectionFPP15KeyedCollectionl @ 10047f20 ====

undefined8
.debug::_CreateCollection__15KeyedCollectionFPP15KeyedCollectionl(int *param_1,undefined8 param_2)

{
  ulonglong uVar1;
  undefined8 uVar2;
  uint local_3c;
  
  uVar2 = 0;
  if (*param_1 == 0) {
    uVar1 = FUN_1009c350(0x20);
    if (uVar1 != 0) {
      ___ct__15KeyedCollectionFv();
    }
    *param_1 = (int)uVar1;
    if ((uVar1 & 0xffffffff) == 0) {
      uVar2 = .glue::MemError();
      _ErrorTerminate((short)uVar2,(ulonglong)local_3c - 0x91c);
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
