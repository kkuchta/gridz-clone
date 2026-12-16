// ==== .__ct__24ButtonPassThruControllerFv @ 1008f0a0 ====

undefined4 * .debug::___ct__24ButtonPassThruControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0xbfc;
  *(undefined2 *)(param_1 + 1) = 0x2e;
  return param_1;
}


// ==== .__dt__24ButtonPassThruControllerFv @ 1008f120 ====

undefined4 * .debug::___dt__24ButtonPassThruControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b53c0;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__24ButtonPassThruControllerFP9WorldItem @ 1008f1c0 ====

longlong .debug::_MakeObject__24ButtonPassThruControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xaa);
  if (lVar1 != 0) {
    ___ct__24ButtonPassThruControllerFv();
  }
  return lVar1;
}


// ==== .DoMethod__24ButtonPassThruControllerFUlUl @ 1008f250 ====

void .debug::_DoMethod__24ButtonPassThruControllerFUlUl(int param_1,int param_2)

{
  undefined8 uVar1;
  
  if (param_2 == *(int *)(param_1 + 0xa6)) {
    if (*(int *)(param_1 + 0x7e) != 0) {
      uVar1 = _GetCommand__5ThingFv(*(undefined4 *)(param_1 + 0xc));
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x7e),uVar1);
    }
  }
  else {
    _DoMethod__10ControllerFUlUl(param_1);
  }
  return;
}


// ==== .SetTriggerMethod__24ButtonPassThruControllerFs @ 1008f320 ====

void .debug::_SetTriggerMethod__24ButtonPassThruControllerFs(int param_1,short param_2)

{
  *(int *)(param_1 + 0xa6) = (int)param_2;
  return;
}
