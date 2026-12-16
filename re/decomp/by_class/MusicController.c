// ==== .__ct__15MusicControllerFv @ 10078d80 ====

undefined4 * .debug::___ct__15MusicControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__14SpinControllerFv();
  *param_1 = ppuVar1 + 0x6de;
  *(undefined1 *)((int)param_1 + 0x12) = 1;
  *(undefined1 *)((int)param_1 + 0x13) = 1;
  return param_1;
}


// ==== .__dt__15MusicControllerFv @ 10078e00 ====

undefined4 * .debug::___dt__15MusicControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3f48;
    ___dt__14SpinControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__15MusicControllerFP5Thing @ 10078e90 ====

undefined8 .debug::_PrivateChange__15MusicControllerFP5Thing(undefined8 param_1,ulonglong param_2)

{
  undefined **ppuVar1;
  undefined8 uVar2;
  undefined1 auStack_20 [4];
  float local_1c;
  
  ppuVar1 = &_toc;
  uVar2 = _PrivateChange__14SpinControllerFP5Thing();
  if ((param_2 & 0xffffffff) != 0) {
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_20);
    if (*(float *)ppuVar1[-0x1c15] < local_1c) {
      _UseThing__5ThingFUc(param_2,0);
      uVar2 = 0;
      if ((param_2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(param_2,1);
      }
    }
  }
  return uVar2;
}


// ==== .MakeObject__15MusicControllerFP9WorldItem @ 10078f70 ====

longlong .debug::_MakeObject__15MusicControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x7e);
  if (lVar1 != 0) {
    ___ct__15MusicControllerFv();
  }
  return lVar1;
}
