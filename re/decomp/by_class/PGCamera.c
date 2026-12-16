// ==== .__ct__8PGCameraFv @ 10004040 ====

int * .debug::___ct__8PGCameraFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__12SpriteCameraFv();
  *param_1 = (int)(ppuVar1 + -0xe5e);
  return param_1;
}


// ==== .__dt__8PGCameraFv @ 100040a0 ====

undefined4 * .debug::___dt__8PGCameraFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100aea58;
    ___dt__12SpriteCameraFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .SetCollisionBox__8PGCameraFv @ 10004130 ====

void .debug::_SetCollisionBox__8PGCameraFv(longlong param_1)

{
  undefined *puVar1;
  double dVar2;
  
  puVar1 = PTR_DAT_100ab074;
  _SetVector((double)*(float *)PTR_DAT_100ab074,(double)*(float *)PTR_DAT_100ab074,
             (double)*(float *)(PTR_DAT_100ab074 + 4),param_1 + 0xa0);
  dVar2 = (double)*(float *)(puVar1 + 8);
  _SetVector(dVar2,dVar2,dVar2,param_1 + 0xac);
  dVar2 = (double)*(float *)(puVar1 + 0xc);
  _SetVector(dVar2,dVar2,dVar2,param_1 + 0xb8);
  _BuildCollisionBox__5ThingFv(param_1);
  return;
}
