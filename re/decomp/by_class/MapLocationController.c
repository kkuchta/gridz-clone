// ==== .__ct__21MapLocationControllerFv @ 1006dc90 ====

int * .debug::___ct__21MapLocationControllerFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = (int)(ppuVar1 + 0x40e);
  return param_1;
}


// ==== .__dt__21MapLocationControllerFv @ 1006dd00 ====

undefined4 * .debug::___dt__21MapLocationControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3408;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__21MapLocationControllerFP5Thing @ 1006dda0 ====

undefined8 .debug::_PrivateChange__21MapLocationControllerFP5Thing(int param_1,undefined8 param_2)

{
  int iVar1;
  int iVar2;
  undefined **ppuVar3;
  short sVar4;
  short sVar5;
  undefined8 uVar6;
  short local_40;
  short local_3e;
  undefined1 auStack_3c [60];
  
  iVar2 = DAT_100b7720;
  ppuVar3 = &_toc;
  uVar6 = 0;
  _CheckTarget__16FollowControllerFv();
  iVar1 = *(int *)(param_1 + 0x7e);
  if ((iVar1 != 0) && (DAT_100b7720 != 0)) {
    uVar6 = 1;
    if (iVar1 != 0) {
      _GetPosition__5ThingFP5RwV3d(iVar1,auStack_3c);
    }
    _World2Tile(auStack_3c,&local_40,&local_3e);
    sVar4 = _GetMapSize__13PowerGridGameFv(iVar2);
    sVar5 = _GetBoardSize__13PowerGridGameFv(iVar2);
    if (sVar5 != 0) {
      _MoveTo__5ThingFfff((double)(float)((double)CONCAT44(0x43300000,
                                                           (int)(short)(((int)sVar4 * (int)local_40)
                                                                       / (int)sVar5) ^ 0x80000000) -
                                         *(double *)ppuVar3[-0x1c40]),
                          (double)(float)((double)CONCAT44(0x43300000,
                                                           (int)(short)(((int)sVar4 * (int)local_3e)
                                                                       / (int)sVar5) ^ 0x80000000) -
                                         *(double *)ppuVar3[-0x1c40]),
                          (double)*(float *)ppuVar3[-0x1c3f],param_2);
    }
  }
  return uVar6;
}


// ==== .MakeObject__21MapLocationControllerFP9WorldItem @ 1006df10 ====

longlong .debug::_MakeObject__21MapLocationControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xa6);
  if (lVar1 != 0) {
    ___ct__21MapLocationControllerFv();
  }
  return lVar1;
}
