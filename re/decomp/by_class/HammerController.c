// ==== .__ct__16HammerControllerFv @ 10096070 ====

undefined4 * .debug::___ct__16HammerControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0xdca;
  *(undefined2 *)(param_1 + 1) = 0x31;
  return param_1;
}


// ==== .__dt__16HammerControllerFv @ 100960f0 ====

undefined4 * .debug::___dt__16HammerControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5af8;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__16HammerControllerFP5Thing @ 10096190 ====

undefined8 .debug::_PrivateChange__16HammerControllerFP5Thing(int param_1)

{
  undefined8 uVar1;
  int iVar2;
  short sVar3;
  
  uVar1 = _PrivateChange__16FollowControllerFP5Thing();
  if (*(int *)(param_1 + 0x7e) == 0) {
    uVar1 = 0;
    _UseThing__5ThingFUc(*(undefined4 *)(param_1 + 0xc),0);
    if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)(param_1 + 0xc),1);
    }
    *(undefined4 *)(param_1 + 0xc) = 0;
  }
  else {
    iVar2 = _GetController__5ThingFv(*(int *)(param_1 + 0x7e));
    if (iVar2 != 0) {
      sVar3 = _GetCurrentStateID__10ControllerFv();
      if (sVar3 == 0x3eb) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x839);
      }
      else {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83a);
      }
    }
  }
  return uVar1;
}


// ==== .MakeObject__16HammerControllerFP9WorldItem @ 100962c0 ====

longlong .debug::_MakeObject__16HammerControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xa6);
  if (lVar1 != 0) {
    ___ct__16HammerControllerFv();
  }
  return lVar1;
}


// ==== .DoMethod__16HammerControllerFUlUl @ 10096340 ====

void .debug::_DoMethod__16HammerControllerFUlUl(undefined8 param_1,int param_2)

{
  if (param_2 == 0x7e4) {
    if (DAT_100b77c4 == 0) {
      _DoHitPost__16HammerControllerFv();
    }
    else {
      _DoNetHitPost__16HammerControllerFP12GridzNetGame();
    }
  }
  else {
    _DoMethod__10ControllerFUlUl();
  }
  return;
}


// ==== .DoHitPost__16HammerControllerFv @ 100963d0 ====

void .debug::_DoHitPost__16HammerControllerFv(int param_1)

{
  longlong lVar1;
  longlong lVar2;
  short sVar4;
  char cVar5;
  undefined8 uVar3;
  int local_5c;
  undefined2 local_30;
  undefined2 local_2e;
  undefined1 auStack_2c [44];
  
  _CheckTarget__16FollowControllerFv();
  if (*(int *)(param_1 + 0x7e) != 0) {
    lVar1 = _GetController__5ThingFv();
    if (lVar1 != 0) {
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
      lVar2 = FUN_100a3200();
      if (lVar2 != 0) {
        sVar4 = _GetWeapons__11PieceSpriteFv(*(undefined4 *)(param_1 + 0x7e));
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
        cVar5 = FUN_100a3200(lVar2,-sVar4);
        uVar3 = _GetOwner__11PieceSpriteFv(lVar2);
        _PostAffected2__13PowerGridGameFsP5Things(DAT_100b7720,uVar3,lVar2,0x34);
        if (cVar5 == '\0') {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
          FUN_100a3200(lVar2,0x7d3);
        }
        else {
          _PostAffected__13PowerGridGameFsP5ThingP5Thing
                    (DAT_100b7720,uVar3,lVar2,*(undefined4 *)(param_1 + 0xc));
          _CheckState__10ControllerFs(lVar1,0x83a);
          _GetPosition__5ThingFP5RwV3d(lVar2,auStack_2c);
          _World2Tile(auStack_2c,&local_30,&local_2e);
          if (*(int *)(local_5c + 0x66ec) != 0) {
            _DestroyPost__5BoardFssUc(*(int *)(local_5c + 0x66ec),local_30,local_2e,1);
          }
        }
      }
    }
  }
  return;
}


// ==== .DoNetHitPost__16HammerControllerFP12GridzNetGame @ 10096560 ====

void .debug::_DoNetHitPost__16HammerControllerFP12GridzNetGame(int param_1,undefined8 param_2)

{
  short sVar5;
  longlong lVar1;
  int iVar4;
  undefined8 uVar2;
  undefined8 uVar3;
  
  sVar5 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
  if (sVar5 == 1) {
    _CheckTarget__16FollowControllerFv(param_1);
    if ((*(int *)(param_1 + 0x7e) != 0) && (lVar1 = _GetController__5ThingFv(), lVar1 != 0)) {
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
      iVar4 = FUN_100a3200();
      if (iVar4 == 0) {
        _CheckState__10ControllerFs(lVar1,0x83a);
      }
      else {
        uVar2 = _GetObjectID__9GDCObjectFv();
        uVar3 = _GetWeapons__11PieceSpriteFv(*(undefined4 *)(param_1 + 0x7e));
        _SendHitPostMessage__12GridzNetGameFss(param_2,uVar2,uVar3);
      }
    }
  }
  return;
}
