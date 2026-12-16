// ==== .__ct__18ShowHideControllerFv @ 10078ff0 ====

undefined4 * .debug::___ct__18ShowHideControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0x6ee;
  *(undefined2 *)(param_1 + 1) = 0x2c;
  return param_1;
}


// ==== .__dt__18ShowHideControllerFv @ 10079070 ====

undefined4 * .debug::___dt__18ShowHideControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3f88;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__18ShowHideControllerFP9WorldItem @ 10079110 ====

longlong .debug::_MakeObject__18ShowHideControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xa6);
  if (lVar1 != 0) {
    ___ct__18ShowHideControllerFv();
  }
  return lVar1;
}


// ==== .PrivateChange__18ShowHideControllerFP5Thing @ 10079190 ====

undefined8 .debug::_PrivateChange__18ShowHideControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  uVar1 = _PrivateChange__16FollowControllerFP5Thing();
  if (*(int *)(param_1 + 0x7e) == 0) {
    _SetVisible__5ThingFUc(param_2,0);
  }
  else {
    _SetVisible__5ThingFUc(param_2,1);
  }
  return uVar1;
}
