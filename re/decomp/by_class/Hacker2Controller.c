// ==== .__ct__17Hacker2ControllerFv @ 10072b80 ====

undefined4 * .debug::___ct__17Hacker2ControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__22RobotBreakerControllerFv();
  *param_1 = ppuVar1 + 0x596;
  param_1[0x5e] = 0;
  return param_1;
}


// ==== .__dt__17Hacker2ControllerFv @ 10072c00 ====

undefined4 * .debug::___dt__17Hacker2ControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3a28;
    ___dt__22RobotBreakerControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__17Hacker2ControllerFP9WorldItem @ 10072ca0 ====

longlong .debug::_MakeObject__17Hacker2ControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x17c);
  if (lVar1 != 0) {
    ___ct__17Hacker2ControllerFv();
  }
  return lVar1;
}


// ==== .DoNormalMove__17Hacker2ControllerFv @ 10072d20 ====

void .debug::_DoNormalMove__17Hacker2ControllerFv(int param_1)

{
  undefined *puVar1;
  longlong lVar2;
  char cVar3;
  undefined8 uVar4;
  
  puVar1 = PTR_DAT_100ab328;
  lVar2 = (ulonglong)*(uint *)(param_1 + 0x178) - (ulonglong)DAT_100b8a5c;
  *(int *)(param_1 + 0x178) = (int)lVar2;
  if (lVar2 < 1) {
    *(undefined4 *)(param_1 + 0x178) = 0;
    _DoNormalMove__22RobotBreakerControllerFv();
  }
  else {
    uVar4 = _ComputeMoveDistance__21RobotWorkerControllerFf((double)*(float *)puVar1);
    cVar3 = _IsDirectionClear__21RobotWorkerControllerFff
                      (uVar4,(double)*(float *)(puVar1 + 4),param_1);
    if (cVar3 != '\0') {
      _MoveByZ__5ThingFfUc(uVar4,*(undefined4 *)(param_1 + 0xc));
    }
  }
  return;
}


// ==== .DoMethod__17Hacker2ControllerFUlUl @ 10072e00 ====

void .debug::_DoMethod__17Hacker2ControllerFUlUl(int param_1,int param_2)

{
  if (param_2 == 0x7d2) {
    *(undefined4 *)(param_1 + 0x178) = 0x14;
  }
  else if ((0x7d1 < param_2) || (param_2 < 0x7d1)) {
    _DoMethod__22RobotBreakerControllerFUlUl();
  }
  return;
}
