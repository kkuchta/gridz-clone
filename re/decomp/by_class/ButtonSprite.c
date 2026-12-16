// ==== .__ct__12ButtonSpriteFv @ 1008d220 ====

undefined4 * .debug::___ct__12ButtonSpriteFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ForegroundFv();
  *param_1 = ppuVar1 + 0xb82;
  *(undefined2 *)(param_1 + 1) = 0x92;
  *(undefined1 *)(param_1 + 0x47) = 0;
  return param_1;
}


// ==== .__dt__12ButtonSpriteFv @ 1008d2a0 ====

undefined4 * .debug::___dt__12ButtonSpriteFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b51d8;
    ___dt__10ForegroundFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__12ButtonSpriteFP9WorldItem @ 1008d330 ====

longlong .debug::_MakeObject__12ButtonSpriteFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x11e);
  if (lVar1 != 0) {
    ___ct__12ButtonSpriteFv();
  }
  return lVar1;
}


// ==== .DoClick__12ButtonSpriteFv @ 1008d3b0 ====

undefined8 .debug::_DoClick__12ButtonSpriteFv(int param_1)

{
  if (*(int *)(param_1 + 0xc) != 0) {
    _CheckState__10ControllerFs(*(int *)(param_1 + 0xc),0x579);
    *(undefined1 *)(param_1 + 0x11c) = 1;
  }
  return 0;
}


// ==== .Project__12ButtonSpriteFP6Camera @ 1008d430 ====

void .debug::_Project__12ButtonSpriteFP6Camera(void)

{
  _Project__10ForegroundFP6Camera();
  return;
}
