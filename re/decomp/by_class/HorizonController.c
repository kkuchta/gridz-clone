// ==== .__ct__17HorizonControllerFv @ 1007a820 ====

undefined4 * .debug::___ct__17HorizonControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0x766;
  *(undefined2 *)(param_1 + 1) = 0x38;
  return param_1;
}


// ==== .__dt__17HorizonControllerFv @ 1007a8a0 ====

undefined4 * .debug::___dt__17HorizonControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4168;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__17HorizonControllerFP5Thing @ 1007a940 ====

undefined8 .debug::_PrivateChange__17HorizonControllerFP5Thing(int param_1,ulonglong param_2)

{
  undefined **ppuVar1;
  undefined1 auStack_20 [4];
  float local_1c;
  
  ppuVar1 = &_toc;
  _CheckTarget__16FollowControllerFv();
  if ((*(int *)(param_1 + 0x7e) != 0) && ((param_2 & 0xffffffff) != 0)) {
    _GetPosition__5ThingFP5RwV3d(*(int *)(param_1 + 0x7e),auStack_20);
    if (*(float *)ppuVar1[-0x1c0e] <= local_1c) {
      _PrivateChange__16FollowControllerFP5Thing(param_1,param_2);
    }
  }
  return 0;
}
