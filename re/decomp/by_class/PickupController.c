// ==== .__ct__16PickupControllerFv @ 1006b940 ====

undefined4 * .debug::___ct__16PickupControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0x326;
  *(undefined2 *)(param_1 + 1) = 0x40;
  return param_1;
}


// ==== .__dt__16PickupControllerFv @ 1006b9c0 ====

undefined4 * .debug::___dt__16PickupControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3068;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__16PickupControllerFP9WorldItem @ 1006ba60 ====

longlong .debug::_MakeObject__16PickupControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xa6);
  if (lVar1 != 0) {
    ___ct__16PickupControllerFv();
  }
  return lVar1;
}


// ==== .DoMethod__16PickupControllerFUlUl @ 1006bae0 ====

void .debug::_DoMethod__16PickupControllerFUlUl(int param_1,int param_2)

{
  if (param_2 == 0x68) {
    _UseThing__5ThingFUc(*(undefined4 *)(param_1 + 0xc),0);
  }
  else if ((param_2 < 0x68) && (0x66 < param_2)) {
    _CheckState__10ControllerFs(param_1,0x51d);
  }
  else {
    _DoMethod__10ControllerFUlUl();
  }
  return;
}
