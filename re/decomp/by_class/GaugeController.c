// ==== .__ct__15GaugeControllerFv @ 1006e8a0 ====

undefined4 * .debug::___ct__15GaugeControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0x450;
  *(undefined2 *)(param_1 + 1) = 0x2f;
  return param_1;
}


// ==== .__dt__15GaugeControllerFv @ 1006e910 ====

undefined4 * .debug::___dt__15GaugeControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3510;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__15GaugeControllerFP9WorldItem @ 1006e9a0 ====

longlong .debug::_MakeObject__15GaugeControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xa6);
  if (lVar1 != 0) {
    ___ct__15GaugeControllerFv();
  }
  return lVar1;
}


// ==== .DoMethod__15GaugeControllerFUlUl @ 1006ea20 ====

void .debug::_DoMethod__15GaugeControllerFUlUl(undefined8 param_1,int param_2)

{
  if (param_2 == 0x533) {
    _SetGaugeValue__15GaugeControllerFv();
  }
  else if ((0x532 < param_2) || (param_2 < 0x532)) {
    _DoMethod__10ControllerFUlUl();
  }
  return;
}


// ==== .SetGaugeValue__15GaugeControllerFv @ 1006eaa0 ====

void .debug::_SetGaugeValue__15GaugeControllerFv(int param_1)

{
  int iVar1;
  short sVar2;
  short sVar3;
  undefined **ppuVar4;
  char cVar5;
  undefined1 auStack_50 [2];
  short local_4e;
  undefined1 auStack_48 [2];
  short local_46;
  short local_42;
  float local_40 [16];
  
  ppuVar4 = &_toc;
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 != 0) {
    cVar5 = _IsEdittable__11GaugeDirectFv(iVar1);
    if (cVar5 != '\0') {
      _GetCurrentMouseLoc__4GameFv(auStack_50,DAT_100b7720);
      _GetGaugeRect__11GaugeDirectFP4Rect(iVar1,auStack_48);
      _GetPosition__5ThingFP5RwV3d(iVar1,local_40);
      sVar2 = local_42 - local_46;
      if (0 < sVar2) {
        sVar3 = (local_4e - local_46) - (short)(int)local_40[0];
        if (sVar2 < sVar3) {
          sVar3 = sVar2;
        }
        if (sVar3 < 0) {
          sVar3 = 0;
        }
        _SetGuageRatio__11GaugeDirectFf
                  ((double)((float)((double)CONCAT44(0x43300000,(int)sVar3 ^ 0x80000000) -
                                   *(double *)ppuVar4[-0x1c3b]) /
                           (float)((double)CONCAT44(0x43300000,(int)sVar2 ^ 0x80000000) -
                                  *(double *)ppuVar4[-0x1c3b])),iVar1);
        _GetScene__4GameFv(DAT_100b7720);
        _HideTheMouse__9HalfSceneFv();
      }
    }
  }
  return;
}
