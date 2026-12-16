// ==== .__ct__16SensorControllerFv @ 10070e90 ====

undefined4 * .debug::___ct__16SensorControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0x53a;
  *(undefined2 *)(param_1 + 1) = 0x49;
  return param_1;
}


// ==== .__dt__16SensorControllerFv @ 10070f10 ====

undefined4 * .debug::___dt__16SensorControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b38b8;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__16SensorControllerFP5Thing @ 10070fb0 ====

undefined8 .debug::_PrivateChange__16SensorControllerFP5Thing(int param_1,undefined8 param_2)

{
  char cVar1;
  
  _CheckTarget__16FollowControllerFv();
  if (*(int *)(param_1 + 0x7e) != 0) {
    _PrivateChange__16FollowControllerFP5Thing(param_1,param_2);
    if (*(int *)(param_1 + 0x7e) == 0) {
      _UseThing__5ThingFUc(param_2,0);
    }
    else {
      cVar1 = _IsActive__5ThingFv();
      if (cVar1 == '\0') {
        _UseThing__5ThingFUc(param_2,0);
      }
    }
  }
  return 1;
}
