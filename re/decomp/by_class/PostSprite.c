// ==== .__ct__10PostSpriteFv @ 1008b670 ====

int * .debug::___ct__10PostSpriteFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__11PieceSpriteFv();
  *param_1 = (int)(ppuVar1 + 0xb30);
  *(undefined2 *)(param_1 + 1) = 0xa4;
  *(undefined1 *)((int)param_1 + 0x14e) = 0;
  param_1[0x54] = -1;
  _BuildCollisionBox__5ThingFv(param_1);
  return param_1;
}


// ==== .__dt__10PostSpriteFv @ 1008b700 ====

undefined4 * .debug::___dt__10PostSpriteFv(undefined4 *param_1,short param_2)

{
  ulonglong uVar1;
  
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5090;
    uVar1 = _GetPlayer__13PowerGridGameFs(DAT_100b7720,*(undefined2 *)(param_1 + 0x4d));
    if ((uVar1 & 0xffffffff) != 0) {
      _RemovePost__17PlayerPieceSpriteFUc(uVar1,*(undefined1 *)((int)param_1 + 0x14e));
    }
    ___dt__11PieceSpriteFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__10PostSpriteFP9WorldItem @ 1008b7c0 ====

longlong .debug::_MakeObject__10PostSpriteFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x154);
  if (lVar1 != 0) {
    ___ct__10PostSpriteFv();
  }
  return lVar1;
}


// ==== .IsPostActive__10PostSpriteFv @ 1008b840 ====

undefined1 .debug::_IsPostActive__10PostSpriteFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x14e);
}


// ==== .SetPostActive__10PostSpriteFUc @ 1008b880 ====

void .debug::_SetPostActive__10PostSpriteFUc(int param_1,char param_2)

{
  short sVar1;
  undefined2 uVar2;
  ulonglong uVar3;
  
  uVar3 = _GetPlayer__13PowerGridGameFs(DAT_100b7720,*(undefined2 *)(param_1 + 0x134));
  if ((uVar3 & 0xffffffff) != 0) {
    if (param_2 == '\0') {
      _AddInactivePost__17PlayerPieceSpriteFUc(uVar3,0);
      uVar2 = (undefined2)
              ((int)(((longlong)*(short *)(param_1 + 0x13e) & 0xffffffffU) >> 0x1f) +
               (int)*(short *)(param_1 + 0x13e) >> 1);
      *(undefined2 *)(param_1 + 0x13e) = uVar2;
      *(undefined2 *)(param_1 + 0x148) = uVar2;
    }
    else {
      _AddActivePost__17PlayerPieceSpriteFUc(uVar3,0);
      sVar1 = *(short *)(param_1 + 0x13e) << 1;
      *(short *)(param_1 + 0x13e) = sVar1;
      *(short *)(param_1 + 0x148) = sVar1;
    }
  }
  *(char *)(param_1 + 0x14e) = param_2;
  return;
}


// ==== .SetOwner__10PostSpriteFs @ 1008b960 ====

void .debug::_SetOwner__10PostSpriteFs(int param_1,undefined8 param_2)

{
  undefined4 uVar1;
  ulonglong uVar2;
  
  uVar1 = DAT_100b7720;
  uVar2 = _GetPlayer__13PowerGridGameFs(DAT_100b7720,*(undefined2 *)(param_1 + 0x134));
  if ((uVar2 & 0xffffffff) != 0) {
    _RemovePost__17PlayerPieceSpriteFUc(uVar2,*(undefined1 *)(param_1 + 0x14e));
  }
  uVar2 = _GetPlayer__13PowerGridGameFs(uVar1,param_2);
  if ((uVar2 & 0xffffffff) != 0) {
    if (*(char *)(param_1 + 0x14e) == '\0') {
      _AddInactivePost__17PlayerPieceSpriteFUc(uVar2,1);
    }
    else {
      _AddActivePost__17PlayerPieceSpriteFUc(uVar2,1);
    }
  }
  _SetOwner__11PieceSpriteFs(param_1,param_2);
  return;
}


// ==== .PulseRing_Post__10PostSpriteFP5ThingP5Thing @ 1008ba50 ====

undefined8
.debug::_PulseRing_Post__10PostSpriteFP5ThingP5Thing(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 uVar4;
  short sVar7;
  undefined8 uVar5;
  undefined8 uVar6;
  char cVar8;
  bool bVar9;
  short sVar10;
  int local_6c;
  undefined2 local_40;
  undefined2 local_3e;
  undefined1 auStack_3c [60];
  
  uVar2 = DAT_100b7720;
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
  lVar3 = FUN_100a3200();
  if (lVar3 != 0) {
    uVar4 = _GetOwner__11PieceSpriteFv();
    sVar7 = _GetOwner__11PieceSpriteFv(param_2);
    sVar10 = (short)uVar4;
    if (sVar10 == sVar7) {
      bVar9 = true;
      iVar1 = *(int *)(local_6c + 0x53f4);
      if ((iVar1 != 0) && (sVar10 != 1)) {
        bVar9 = false;
      }
      if ((DAT_100b8abc != 0) && (bVar9)) {
        uVar5 = _GetWeapons__11PieceSpriteFv(lVar3);
        FUN_100a3200(param_2,uVar5);
        if (iVar1 != 0) {
          uVar5 = _GetObjectID__9GDCObjectFv(param_2);
          uVar6 = _GetCurrentArmor__11PieceSpriteFv(param_2);
          _SendDamagePostMessage__12GridzNetGameFss(iVar1,uVar5,uVar6);
        }
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(param_2,0x7d4);
        _PostAffected__13PowerGridGameFsP5ThingP5Thing(uVar2,uVar4,param_2,lVar3);
        _GetPosition__5ThingFP5RwV3d(param_2,auStack_3c);
        _World2Tile(auStack_3c,&local_40,&local_3e);
        cVar8 = _ActivatePost__5BoardFsss(DAT_100b8abc,local_40,local_3e,uVar4);
        _RepairPost__5BoardFss(DAT_100b8abc,local_40,local_3e);
        if (cVar8 != '\0') {
          if (sVar10 == 1) {
            _StartSoundEffectIfInScene__11SoundSystemFsP5Thing(DAT_100b7724,0x6979,lVar3);
            if (iVar1 != 0) {
              uVar4 = _GetObjectID__9GDCObjectFv(param_2);
              _SendShortMessage__7NetGameFss(iVar1,0x49,uVar4);
            }
          }
          else {
            _StartSoundEffectIfInScene__11SoundSystemFsP5Thing(DAT_100b7724,0x697a,lVar3);
          }
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
          FUN_100a3200(param_1,0x44f);
        }
      }
    }
    else {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(param_1,0x44f);
    }
  }
  return 0;
}


// ==== .FlailBall_Post__10PostSpriteFP5ThingP5Thing @ 1008bcd0 ====

undefined8
.debug::_FlailBall_Post__10PostSpriteFP5ThingP5Thing(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  undefined **ppuVar2;
  undefined8 uVar3;
  short sVar6;
  undefined8 uVar4;
  undefined8 uVar5;
  char cVar7;
  int local_5c;
  undefined2 local_30;
  undefined2 local_2e;
  undefined1 auStack_2c [44];
  
  ppuVar2 = &_toc;
  uVar3 = _GetOwner__11PieceSpriteFv(param_2);
  sVar6 = _GetOwner__11PieceSpriteFv(param_1);
  if (sVar6 != (short)uVar3) {
    puVar1 = ppuVar2[0x14fd];
    _SetType__5ThingFs(param_1,0);
    uVar4 = _GetWeapons__11PieceSpriteFv(param_1);
    if (puVar1 == (undefined *)0x0) {
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
      cVar7 = FUN_100a3200(param_2,-(short)uVar4);
      _PostAffected2__13PowerGridGameFsP5Things
                (*(undefined4 *)(local_5c + 0x5350),uVar3,param_2,0x36);
      if (cVar7 == '\0') {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(param_2,0x7d3);
      }
      else {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(param_2,0x83a);
        _GetPosition__5ThingFP5RwV3d(param_2,auStack_2c);
        _World2Tile(auStack_2c,&local_30,&local_2e);
        if (*(int *)(local_5c + 0x66ec) != 0) {
          _DestroyPost__5BoardFssUc(*(int *)(local_5c + 0x66ec),local_30,local_2e,1);
        }
      }
    }
    else if (sVar6 == 1) {
      uVar5 = _GetObjectID__9GDCObjectFv(param_2);
      _SendHitPostMessage__12GridzNetGameFss(puVar1,uVar5,uVar4);
    }
    _StartSoundEffectIfInScene__11SoundSystemFsP5Thing(DAT_100b7724,0x697f,param_1);
    if ((short)uVar3 == 1) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b7724,0x698d);
    }
    else {
      _StartSoundEffectIfInScene__11SoundSystemFsP5Thing(DAT_100b7724,0x6989,param_1);
    }
  }
  return 0;
}


// ==== .ApplyDamage__10PostSpriteFs @ 1008bef0 ====

void .debug::_ApplyDamage__10PostSpriteFs(int param_1,undefined8 param_2)

{
  undefined4 uVar1;
  undefined2 local_20;
  undefined2 local_1e [15];
  
  uVar1 = DAT_100b7720;
  if ((((short)param_2 < 0) && (DAT_100b8ad8 != '\0')) && (*(short *)(param_1 + 0x134) == 1)) {
    _ComputeMapLocation__10PostSpriteFPsPs(param_1,&local_20,local_1e);
    _MakeHackerBlip__13PowerGridGameFss(uVar1,local_20,local_1e[0]);
  }
  _ApplyDamage__11PieceSpriteFs(param_1,param_2);
  return;
}


// ==== .SetPostBlipState__10PostSpriteFUc @ 1008bfc0 ====

void .debug::_SetPostBlipState__10PostSpriteFUc(undefined1 param_1)

{
  DAT_100b8ad8 = param_1;
  return;
}


// ==== .ComputeMapLocation__10PostSpriteFPsPs @ 1008c000 ====

void .debug::_ComputeMapLocation__10PostSpriteFPsPs
               (longlong param_1,undefined8 param_2,undefined8 param_3)

{
  _ComputeMapLocation__13PowerGridGameFP5RwV3dPsPs(DAT_100b7720,param_1 + 100,param_2,param_3);
  return;
}


// ==== .ArePostBlipsOn__10PostSpriteFv @ 1008c080 ====

undefined1 .debug::_ArePostBlipsOn__10PostSpriteFv(void)

{
  return DAT_100b8ad8;
}


// ==== .GetPlantTime__10PostSpriteFv @ 1008c0c0 ====

undefined4 .debug::_GetPlantTime__10PostSpriteFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x150);
}


// ==== .SetPlantTime__10PostSpriteFUl @ 1008c100 ====

void .debug::_SetPlantTime__10PostSpriteFUl(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x150) = param_2;
  return;
}
