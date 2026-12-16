// ==== .__ct__15TowerControllerFv @ 1007b4d0 ====

undefined4 * .debug::___ct__15TowerControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0x812;
  *(undefined4 *)((int)param_1 + 0xa6) = 0;
  return param_1;
}


// ==== .__dt__15TowerControllerFv @ 1007b540 ====

undefined4 * .debug::___dt__15TowerControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4418;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__15TowerControllerFP5Thing @ 1007b5d0 ====

void .debug::_PrivateChange__15TowerControllerFP5Thing(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  
  cVar1 = _CheckTileOwner__15TowerControllerFP11PieceSprite();
  if (cVar1 == '\0') {
    _PrivateChange__14SpinControllerFP5Thing(param_1,param_2);
    _PrivateChange__16FollowControllerFP5Thing(param_1,param_2);
  }
  return;
}


// ==== .CheckTileOwner__15TowerControllerFP11PieceSprite @ 1007b680 ====

undefined8 .debug::_CheckTileOwner__15TowerControllerFP11PieceSprite(int param_1,ulonglong param_2)

{
  short sVar2;
  short sVar3;
  int iVar1;
  undefined8 uVar4;
  undefined2 local_30;
  undefined2 local_2e;
  undefined1 auStack_2c [44];
  
  uVar4 = 0;
  if (DAT_100b8abc != 0) {
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_2c);
    _World2Tile(auStack_2c,&local_30,&local_2e);
    sVar2 = _GetTileOwner__5BoardFll(DAT_100b8abc,local_30,local_2e);
    sVar3 = _GetOwner__11PieceSpriteFv(param_2);
    if (sVar2 != sVar3) {
      sVar3 = 0;
      for (sVar2 = 0; sVar2 < 1; sVar2 = sVar2 + 1) {
        iVar1 = _Fire__11TrailSpriteFP5Thing(param_2);
        if (iVar1 != 0) {
          uVar4 = _GetController__5ThingFv();
          _SetTicks__15TrailControllerFs(uVar4,sVar3);
        }
        sVar3 = sVar3 + 2;
      }
      if (*(int *)(param_1 + 0x7e) != 0) {
        _UseThing__5ThingFUc(*(int *)(param_1 + 0x7e),0);
        if (*(int *)(param_1 + 0x7e) != 0) {
                    /* VCALL slot 0x8: __dt */
          FUN_100a3200(*(int *)(param_1 + 0x7e),1);
        }
        _NilTarget__16FollowControllerFv(param_1);
      }
      _SetTileThing__5BoardFllP5Thing(DAT_100b8abc,local_30,local_2e,0);
      _UseThing__5ThingFUc(param_2,0);
      if ((param_2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(param_2,1);
      }
      uVar4 = 1;
    }
  }
  return uVar4;
}


// ==== .MakeObject__15TowerControllerFP9WorldItem @ 1007b840 ====

longlong .debug::_MakeObject__15TowerControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xaa);
  if (lVar1 != 0) {
    ___ct__15TowerControllerFv();
  }
  return lVar1;
}


// ==== .PossibleTarget__15TowerControllerFP5Thing @ 1007b8c0 ====

void .debug::_PossibleTarget__15TowerControllerFP5Thing(void)

{
  return;
}
