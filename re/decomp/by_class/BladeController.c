// ==== .__ct__15BladeControllerFv @ 1006fbc0 ====

undefined4 * .debug::___ct__15BladeControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__14SpinControllerFv();
  *param_1 = ppuVar1 + 0x4e6;
  *(undefined4 *)((int)param_1 + 0x7e) = 0;
  *(undefined1 *)((int)param_1 + 0x12) = 1;
  return param_1;
}


// ==== .__dt__15BladeControllerFv @ 1006fc40 ====

undefined4 * .debug::___dt__15BladeControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3768;
    ___dt__14SpinControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__15BladeControllerFP9WorldItem @ 1006fcd0 ====

longlong .debug::_MakeObject__15BladeControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x82);
  if (lVar1 != 0) {
    ___ct__15BladeControllerFv();
  }
  return lVar1;
}


// ==== .PrivateChange__15BladeControllerFP5Thing @ 1006fd50 ====

undefined8 .debug::_PrivateChange__15BladeControllerFP5Thing(int param_1,ulonglong param_2)

{
  undefined *puVar1;
  uint uVar2;
  
  puVar1 = PTR_DAT_100ab300;
  if (param_2 != 0) {
    _RotateBy__5ThingFfff
              ((double)*(float *)PTR_DAT_100ab300,
               (double)(*(float *)(PTR_DAT_100ab300 + 4) *
                       (float)((double)CONCAT44(0x43300000,DAT_100b8a5c + 3) -
                              *(double *)PTR_DAT_100ab2fc)),(double)*(float *)PTR_DAT_100ab300,
               param_2);
    _ImpetusTo__5ThingFfffUc
              ((double)*(float *)puVar1,(double)*(float *)(puVar1 + 8),
               (double)*(float *)(puVar1 + 0xc),param_2);
    uVar2 = *(int *)(param_1 + 0x7e) + DAT_100b8a5c;
    *(uint *)(param_1 + 0x7e) = uVar2;
    if ((0x2d < uVar2) && (_UseThing__5ThingFUc(param_2,0), (param_2 & 0xffffffff) != 0)) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_2,1);
    }
  }
  return 0;
}
