// ==== .__ct__13SensorSprite2Fv @ 1008f840 ====

undefined4 * .debug::___ct__13SensorSprite2Fv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__12SensorSpriteFv();
  *param_1 = ppuVar1 + 0xc31;
  *(undefined1 *)(param_1 + 10) = 1;
  *(undefined1 *)((int)param_1 + 0x27) = 1;
  *(undefined2 *)(param_1 + 4) = 0x16;
  return param_1;
}


// ==== .__dt__13SensorSprite2Fv @ 1008f8c0 ====

undefined4 * .debug::___dt__13SensorSprite2Fv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5494;
    ___dt__12SensorSpriteFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .Init__13SensorSprite2Fv @ 1008f950 ====

void .debug::_Init__13SensorSprite2Fv(void)

{
  _Init__10BackgroundFv();
  return;
}


// ==== .PrivateUseThing__13SensorSprite2FUc @ 1008f9a0 ====

void .debug::_PrivateUseThing__13SensorSprite2FUc(void)

{
  _PrivateUseThing__5ThingFUc();
  return;
}


// ==== .MakeObject__13SensorSprite2FP9WorldItem @ 1008fa00 ====

longlong .debug::_MakeObject__13SensorSprite2FP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x134);
  if (lVar1 != 0) {
    ___ct__13SensorSprite2Fv();
  }
  return lVar1;
}
