// ==== .__ct__15FloatControllerFv @ 1006b6d0 ====

undefined4 * .debug::___ct__15FloatControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ControllerFv();
  *param_1 = ppuVar1 + 0x316;
  *(undefined2 *)(param_1 + 1) = 0xe;
  return param_1;
}


// ==== .__dt__15FloatControllerFv @ 1006b740 ====

undefined4 * .debug::___dt__15FloatControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3028;
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__15FloatControllerFP5Thing @ 1006b7d0 ====

undefined8 .debug::_PrivateChange__15FloatControllerFP5Thing(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  int local_7c;
  undefined1 auStack_50 [4];
  float local_4c;
  undefined1 auStack_44 [12];
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  
  puVar1 = PTR_DAT_100ab2b0;
  _GetLimits__10Sprite_gdcFP5RwV3dP5RwV3d(param_2,auStack_50,auStack_44);
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
  FUN_100a3200(param_2);
  _GetPosition__5ThingFP5RwV3d(param_2,&local_38);
  if ((double)(local_4c + *(float *)puVar1) < (double)local_34) {
    _ImpetusBy__5ThingFfffUc
              ((double)*(float *)(puVar1 + 4),
               -(double)(*(float *)(local_7c + 0x38c) *
                        (float)((double)CONCAT44(0x43300000,*(undefined4 *)(local_7c + 0x668c)) -
                               **(double **)(local_7c + -0x7124))),(double)*(float *)(puVar1 + 4),
               param_2);
  }
  else {
    _MoveTo__5ThingFfff((double)local_38,(double)(local_4c + *(float *)puVar1),(double)local_30,
                        param_2);
    _GetVelocity__5ThingFP5RwV3d(param_2,&local_2c);
    if ((double)local_28 < (double)*(float *)(puVar1 + 4)) {
      _ImpetusTo__5ThingFfffUc
                ((double)local_2c,(double)*(float *)(puVar1 + 4),(double)local_24,param_2);
    }
  }
  return 0;
}
