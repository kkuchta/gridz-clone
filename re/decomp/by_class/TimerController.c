// ==== .__ct__15TimerControllerFv @ 100799c0 ====

undefined4 * .debug::___ct__15TimerControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ControllerFv();
  *param_1 = ppuVar1 + 0x734;
  *(undefined2 *)(param_1 + 1) = 6;
  *(undefined4 *)((int)param_1 + 0x76) = 0;
  *(undefined4 *)((int)param_1 + 0x7a) = 0;
  return param_1;
}


// ==== .__dt__15TimerControllerFv @ 10079a40 ====

undefined4 * .debug::___dt__15TimerControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b40a0;
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__15TimerControllerFP9WorldItem @ 10079ad0 ====

longlong .debug::_MakeObject__15TimerControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x7e);
  if (lVar1 != 0) {
    ___ct__15TimerControllerFv();
  }
  return lVar1;
}


// ==== .SetInterval__15TimerControllerFl @ 10079b50 ====

void .debug::_SetInterval__15TimerControllerFl(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x76) = param_2;
  return;
}


// ==== .PrivateChange__15TimerControllerFP5Thing @ 10079b90 ====

undefined8 .debug::_PrivateChange__15TimerControllerFP5Thing(int param_1)

{
  longlong lVar1;
  
  if (*(int *)(param_1 + 0x76) != 0) {
    lVar1 = (ulonglong)*(uint *)(param_1 + 0x7a) - (ulonglong)DAT_100b8a5c;
    *(int *)(param_1 + 0x7a) = (int)lVar1;
    if (lVar1 < 0) {
      _CheckState__10ControllerFs(param_1,0x192);
      *(undefined4 *)(param_1 + 0x7a) = *(undefined4 *)(param_1 + 0x76);
    }
  }
  return 0;
}
