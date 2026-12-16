// ==== .__ct__16CameraControllerFv @ 1006f970 ====

undefined4 * .debug::___ct__16CameraControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0x4d2;
  *(undefined2 *)(param_1 + 1) = 0x34;
  return param_1;
}


// ==== .__dt__16CameraControllerFv @ 1006f9f0 ====

undefined4 * .debug::___dt__16CameraControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3718;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__16CameraControllerFP5Thing @ 1006fa90 ====

undefined8 .debug::_PrivateChange__16CameraControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  undefined1 auStack_30 [4];
  float local_2c;
  float local_24;
  float local_20;
  
  ppuVar1 = &_toc;
  _CheckTarget__16FollowControllerFv();
  if (*(int *)(param_1 + 0x7e) != 0) {
    _PrivateChange__16FollowControllerFP5Thing(param_1,param_2);
    _GetRotationMomentum__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0x7e),auStack_30);
    _GetRotation__5ThingFP5RwV3d(param_2,&local_24);
    _RotateTo__5ThingFfff
              ((double)local_24,(double)local_20,-(double)(*(float *)ppuVar1[-0x1c36] * local_2c),
               param_2);
  }
  return 1;
}


// ==== .DrawDebugInfo__16CameraControllerFP6Window @ 1006fb70 ====

void .debug::_DrawDebugInfo__16CameraControllerFP6Window(void)

{
  return;
}
