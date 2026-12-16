// ==== .__ct__16ShadowControllerFv @ 10086750 ====

undefined4 * .debug::___ct__16ShadowControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0xa52;
  *(undefined2 *)(param_1 + 1) = 0x4a;
  return param_1;
}


// ==== .__dt__16ShadowControllerFv @ 100867d0 ====

undefined4 * .debug::___dt__16ShadowControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4d18;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .SetFollowPosition__16ShadowControllerFP5Thing @ 10086870 ====

void .debug::_SetFollowPosition__16ShadowControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  float local_20 [2];
  float local_18;
  
  ppuVar1 = &_toc;
  _CheckTarget__16FollowControllerFv();
  if ((*(int *)(param_1 + 0x7e) != 0) && (*(char *)(param_1 + 0xa1) != '\0')) {
    _GetPosition__5ThingFP5RwV3d(*(int *)(param_1 + 0x7e),local_20);
    _MoveTo__5ThingFfff((double)local_20[0],(double)*(float *)ppuVar1[-0x1bfc],(double)local_18,
                        param_2);
  }
  return;
}


// ==== .PrivateChange__16ShadowControllerFP5Thing @ 10086930 ====

undefined8 .debug::_PrivateChange__16ShadowControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  _CheckTarget__16FollowControllerFv();
  if (*(int *)(param_1 + 0x7e) == 0) {
    _UseThing__5ThingFUc(*(undefined4 *)(param_1 + 0xc),0);
    if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)(param_1 + 0xc),1);
    }
    *(undefined4 *)(param_1 + 0xc) = 0;
  }
  else {
    _PrivateChange__16FollowControllerFP5Thing(param_1,param_2);
    uVar1 = 1;
  }
  return uVar1;
}


// ==== .MakeObject__16ShadowControllerFP9WorldItem @ 10086a20 ====

longlong .debug::_MakeObject__16ShadowControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xa6);
  if (lVar1 != 0) {
    ___ct__16ShadowControllerFv();
  }
  return lVar1;
}
