// ==== .__ct__23PowerGridGameControllerFv @ 100775f0 ====

int * .debug::___ct__23PowerGridGameControllerFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__14GameControllerFv();
  *param_1 = (int)(ppuVar1 + 0x698);
  return param_1;
}


// ==== .__dt__23PowerGridGameControllerFv @ 10077660 ====

undefined4 * .debug::___dt__23PowerGridGameControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3e30;
    ___dt__14GameControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__23PowerGridGameControllerFP5Thing @ 10077700 ====

void .debug::_PrivateChange__23PowerGridGameControllerFP5Thing(int param_1,undefined8 param_2)

{
  longlong lVar1;
  
  if (0 < (int)*(uint *)(param_1 + 0x7a)) {
    lVar1 = (ulonglong)*(uint *)(param_1 + 0x7a) - (ulonglong)DAT_100b8a5c;
    *(int *)(param_1 + 0x7a) = (int)lVar1;
    if (lVar1 < 1) {
      *(undefined4 *)(param_1 + 0x7a) = 0;
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x76),0x191);
    }
  }
  _PrivateChange__10ControllerFP5Thing(param_1,param_2);
  return;
}
