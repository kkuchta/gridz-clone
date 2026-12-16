// ==== .__ct__22UIStationaryControllerFv @ 1006d770 ====

int * .debug::___ct__22UIStationaryControllerFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__14UI3DControllerFv();
  *param_1 = (int)(ppuVar1 + 0x3ec);
  return param_1;
}


// ==== .__dt__22UIStationaryControllerFv @ 1006d7e0 ====

undefined4 * .debug::___dt__22UIStationaryControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3380;
    ___dt__14UI3DControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__22UIStationaryControllerFP5Thing @ 1006d880 ====

undefined8 .debug::_PrivateChange__22UIStationaryControllerFP5Thing(void)

{
  _GetCurrentKeyboardSnapShot();
  return 1;
}
