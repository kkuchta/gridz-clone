// ==== .__ct__14GameControllerFv @ 100796a0 ====

undefined4 * .debug::___ct__14GameControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ControllerFv();
  *param_1 = ppuVar1 + 0x724;
  *(undefined2 *)(param_1 + 1) = 0xf;
  *(undefined4 *)((int)param_1 + 0x76) = 0;
  *(undefined4 *)((int)param_1 + 0x7a) = 0;
  return param_1;
}


// ==== .__dt__14GameControllerFv @ 10079720 ====

undefined4 * .debug::___dt__14GameControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4060;
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .SetGame__14GameControllerFP4Game @ 100797b0 ====

void .debug::_SetGame__14GameControllerFP4Game(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x76) = param_2;
  return;
}


// ==== .DoMethod__14GameControllerFUlUl @ 100797f0 ====

void .debug::_DoMethod__14GameControllerFUlUl(int param_1)

{
  if (*(int *)(param_1 + 0x76) != 0) {
                    /* VCALL slot 0x54: DoDistortedMove | DoMethod | GetField | HasConnectionFailed
                       | IsVisible | ReadyFrame | SetBackgroundOffset | SetTileLocation | StartDrag
                        */
    FUN_100a3200();
  }
  return;
}


// ==== .StartTimer__14GameControllerFl @ 10079860 ====

void .debug::_StartTimer__14GameControllerFl(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x7a) = param_2;
  return;
}


// ==== .PrivateChange__14GameControllerFP5Thing @ 100798a0 ====

void .debug::_PrivateChange__14GameControllerFP5Thing(int param_1,undefined8 param_2)

{
  longlong lVar1;
  char cVar2;
  
  lVar1 = (ulonglong)*(uint *)(param_1 + 0x7a) - (ulonglong)DAT_100b8a5c;
  *(int *)(param_1 + 0x7a) = (int)lVar1;
  if (lVar1 < 0) {
    *(undefined4 *)(param_1 + 0x7a) = 0;
    cVar2 = _GetDemoGame__4GameFv(*(undefined4 *)(param_1 + 0x76));
    if (cVar2 != '\0') {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x76),0x355);
    }
  }
  _PrivateChange__10ControllerFP5Thing(param_1,param_2);
  return;
}


// ==== .GetGameTimer__14GameControllerFv @ 10079970 ====

int .debug::_GetGameTimer__14GameControllerFv(int param_1)

{
  if (*(int *)(param_1 + 0x7a) < 1) {
    return 0;
  }
  return *(int *)(param_1 + 0x7a);
}
