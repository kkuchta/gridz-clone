// ==== .__ct__16ForegroundDirectFv @ 1006f600 ====

undefined4 * .debug::___ct__16ForegroundDirectFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ForegroundFv();
  *param_1 = ppuVar1 + 0x4b2;
  *(undefined2 *)(param_1 + 0x3f) = 4;
  _SetForeColor__16ForegroundDirectFsss(param_1,0,0,0);
  _SetBackColor__16ForegroundDirectFsss
            (param_1,0xffffffffffffffff,0xffffffffffffffff,0xffffffffffffffff);
  return param_1;
}


// ==== .__dt__16ForegroundDirectFv @ 1006f6b0 ====

undefined4 * .debug::___dt__16ForegroundDirectFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3698;
    ___dt__10ForegroundFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .AddToScene__16ForegroundDirectFP6Camera @ 1006f750 ====

void .debug::_AddToScene__16ForegroundDirectFP6Camera(int param_1)

{
  float fVar1;
  float fVar2;
  
  if (*(int *)(param_1 + 0xf2) != 0) {
    fVar1 = *(float *)(param_1 + 0x7c);
    fVar2 = *(float *)(param_1 + 0x80);
    _BuildSourceRect__9OffScreenFP4Rects
              (*(int *)(param_1 + 0xf2),param_1 + 0x128,*(undefined2 *)(param_1 + 0x114));
    .glue::OffsetRect(param_1 + 0x128,(short)(int)fVar1 - *(short *)(param_1 + 0x12a),
                      (short)(int)fVar2 - *(short *)(param_1 + 0x128));
    _CopyTo__9OffScreenFP13OpaqueGrafPtrsP4Rects
              (*(undefined4 *)(param_1 + 0xf2),0,*(undefined2 *)(param_1 + 0xf6),param_1 + 0x128,
               *(undefined2 *)(param_1 + 0x114));
  }
  return;
}


// ==== .SetBackColor__16ForegroundDirectFsss @ 1006f850 ====

void .debug::_SetBackColor__16ForegroundDirectFsss
               (int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  *(undefined2 *)(param_1 + 0x11c) = param_2;
  *(undefined2 *)(param_1 + 0x11e) = param_3;
  *(undefined2 *)(param_1 + 0x120) = param_4;
  return;
}


// ==== .SetForeColor__16ForegroundDirectFsss @ 1006f8a0 ====

void .debug::_SetForeColor__16ForegroundDirectFsss
               (int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  *(undefined2 *)(param_1 + 0x122) = param_2;
  *(undefined2 *)(param_1 + 0x124) = param_3;
  *(undefined2 *)(param_1 + 0x126) = param_4;
  return;
}


// ==== .MakeObject__16ForegroundDirectFP9WorldItem @ 1006f8f0 ====

longlong .debug::_MakeObject__16ForegroundDirectFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x130);
  if (lVar1 != 0) {
    ___ct__16ForegroundDirectFv();
  }
  return lVar1;
}
