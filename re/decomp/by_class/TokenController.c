// ==== .__ct__15TokenControllerFv @ 10079c30 ====

undefined4 * .debug::___ct__15TokenControllerFv(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined **ppuVar2;
  
  ppuVar2 = &_toc;
  ___ct__14SpinControllerFv();
  puVar1 = (undefined4 *)ppuVar2[-0x1c11];
  *param_1 = ppuVar2 + 0x746;
  *(undefined4 *)((int)param_1 + 0x76) = *puVar1;
  *(undefined2 *)((int)param_1 + 0x7e) = 0;
  return param_1;
}


// ==== .__dt__15TokenControllerFv @ 10079cb0 ====

undefined4 * .debug::___dt__15TokenControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b40e8;
    ___dt__14SpinControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__15TokenControllerFP5Thing @ 10079d40 ====

void .debug::_PrivateChange__15TokenControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined4 uVar1;
  undefined **ppuVar2;
  undefined8 uVar3;
  ushort uVar4;
  undefined2 local_20;
  undefined2 local_1e;
  undefined1 auStack_1c [28];
  
  uVar1 = DAT_100b7720;
  ppuVar2 = &_toc;
  _GetPosition__5ThingFP5RwV3d(param_2,auStack_1c);
  _World2Tile(auStack_1c,&local_20,&local_1e);
  uVar3 = _GetTileOwner__5BoardFll(ppuVar2[0x19bb],local_20,local_1e);
  if ((short)uVar3 == 0) {
    _CheckState__10ControllerFs(param_1,0x7d2);
    *(undefined2 *)(param_1 + 0x7e) = 0;
  }
  else {
                    /* VCALL slot 0x104: GetPlayerColor */
    uVar4 = FUN_100a3200(uVar1,uVar3);
    _SetTransferMode__10BackgroundFs(param_2,uVar4 | 0x24);
    *(short *)(param_1 + 0x7e) = (short)uVar3;
    _CheckState__10ControllerFs(param_1,0x7d1);
  }
  _PrivateChange__14SpinControllerFP5Thing(param_1,param_2);
  return;
}


// ==== .MakeObject__15TokenControllerFP9WorldItem @ 10079e80 ====

longlong .debug::_MakeObject__15TokenControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x80);
  if (lVar1 != 0) {
    ___ct__15TokenControllerFv();
  }
  return lVar1;
}


// ==== .DoMethod__15TokenControllerFUlUl @ 10079f00 ====

void .debug::_DoMethod__15TokenControllerFUlUl(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = DAT_100b7720;
  if (param_2 == 0x2be) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    FUN_100a3200(DAT_100b7724,0x6988);
    iVar2 = _GetPlayer__13PowerGridGameFs(uVar1,*(undefined2 *)(param_1 + 0x7e));
    if (iVar2 != 0) {
      _RemoveToken__17PlayerPieceSpriteFv();
    }
  }
  else if ((param_2 < 0x2be) && (700 < param_2)) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    FUN_100a3200(DAT_100b7724,0x6987);
    iVar2 = _GetPlayer__13PowerGridGameFs(uVar1,*(undefined2 *)(param_1 + 0x7e));
    if (iVar2 != 0) {
      _AddToken__17PlayerPieceSpriteFv();
    }
  }
  else {
    _DoMethod__10ControllerFUlUl(param_1);
  }
  return;
}
