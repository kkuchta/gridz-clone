// ==== .__ct__16CursorControllerFv @ 10096680 ====

undefined4 * .debug::___ct__16CursorControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ControllerFv();
  *param_1 = ppuVar1 + 0xdde;
  *(undefined2 *)(param_1 + 1) = 0x51;
  return param_1;
}


// ==== .__dt__16CursorControllerFv @ 10096700 ====

undefined4 * .debug::___dt__16CursorControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5b48;
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__16CursorControllerFP9WorldItem @ 100967a0 ====

longlong .debug::_MakeObject__16CursorControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x76);
  if (lVar1 != 0) {
    ___ct__16CursorControllerFv();
  }
  return lVar1;
}


// ==== .PrivateChange__16CursorControllerFP5Thing @ 10096820 ====

undefined8 .debug::_PrivateChange__16CursorControllerFP5Thing(int param_1)

{
  undefined **ppuVar1;
  undefined8 uVar2;
  char cVar3;
  undefined1 local_30 [4];
  short local_2c;
  short local_2a;
  
  ppuVar1 = &_toc;
  uVar2 = _GetScene__4GameFv(DAT_100b7720);
  if (*(int *)(param_1 + 0xc) != 0) {
    _GetCurrentMouseLoc__4GameFv(&local_2c,DAT_100b7720);
    cVar3 = _IsPointInView__9HalfSceneFP5Point(uVar2,local_30);
    if (cVar3 != '\0') {
      _MoveTo__5ThingFfff((double)(float)((double)CONCAT44(0x43300000,
                                                           (int)local_2a - 1U ^ 0x80000000) -
                                         *(double *)ppuVar1[-0x1bd7]),
                          (double)(float)((double)CONCAT44(0x43300000,
                                                           (int)local_2c - 1U ^ 0x80000000) -
                                         *(double *)ppuVar1[-0x1bd7]),
                          (double)*(float *)ppuVar1[-0x1bd6],*(undefined4 *)(param_1 + 0xc));
    }
  }
  return 0;
}
