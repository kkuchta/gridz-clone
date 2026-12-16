// ==== .__ct__20TextBackgroundDirectFv @ 10096950 ====

undefined4 * .debug::___ct__20TextBackgroundDirectFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__14TextBackgroundFv();
  *param_1 = ppuVar1 + 0xdee;
  *(undefined2 *)(param_1 + 1) = 0xe1;
  return param_1;
}


// ==== .__dt__20TextBackgroundDirectFv @ 100969d0 ====

undefined4 * .debug::___dt__20TextBackgroundDirectFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5b88;
    ___dt__14TextBackgroundFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .AddToScene__20TextBackgroundDirectFP6Camera @ 10096a70 ====

void .debug::_AddToScene__20TextBackgroundDirectFP6Camera(int param_1)

{
  float fVar1;
  float fVar2;
  
  if (*(int *)(param_1 + 0xf2) != 0) {
    fVar1 = *(float *)(param_1 + 0x7c);
    fVar2 = *(float *)(param_1 + 0x80);
    _BuildSourceRect__9OffScreenFP4Rects
              (*(int *)(param_1 + 0xf2),param_1 + 0x22a,*(undefined2 *)(param_1 + 0x114));
    .glue::OffsetRect(param_1 + 0x22a,(short)(int)fVar1 - *(short *)(param_1 + 0x22c),
                      (short)(int)fVar2 - *(short *)(param_1 + 0x22a));
    _CopyTo__9OffScreenFP13OpaqueGrafPtrsP4Rects
              (*(undefined4 *)(param_1 + 0xf2),0,*(undefined2 *)(param_1 + 0xf6),param_1 + 0x22a,
               *(undefined2 *)(param_1 + 0x114));
  }
  return;
}


// ==== .MakeObject__20TextBackgroundDirectFP9WorldItem @ 10096b70 ====

longlong .debug::_MakeObject__20TextBackgroundDirectFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x232);
  if (lVar1 != 0) {
    ___ct__20TextBackgroundDirectFv();
  }
  return lVar1;
}
