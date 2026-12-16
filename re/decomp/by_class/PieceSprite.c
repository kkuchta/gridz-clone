// ==== .__ct__11PieceSpriteFv @ 10088fc0 ====

int * .debug::___ct__11PieceSpriteFv(int *param_1)

{
  int iVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  double dVar4;
  
  puVar2 = PTR_DAT_100ab40c;
  ppuVar3 = &_toc;
  ___ct__10Sprite_gdcFv();
  iVar1 = *(int *)puVar2;
  *param_1 = (int)(ppuVar3 + 0xadd);
  *(undefined2 *)(param_1 + 1) = 0x9f;
  *(undefined2 *)(param_1 + 0x53) = 1;
  *(undefined2 *)(param_1 + 0x4d) = 0;
  *(undefined2 *)((int)param_1 + 0x136) = 0;
  param_1[0x39] = iVar1;
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
  FUN_100a3200(param_1);
  dVar4 = (double)*(float *)(puVar2 + 4);
  *(undefined1 *)((int)param_1 + 0x14a) = 0;
  _SetStats__11PieceSpriteFfssff(dVar4,dVar4,dVar4,param_1);
  _SetVector((double)*(float *)(puVar2 + 8),(double)*(float *)(puVar2 + 0xc),
             (double)*(float *)(puVar2 + 8),param_1 + 0x2b);
  _SetVector((double)*(float *)puVar2,(double)*(float *)(puVar2 + 0x10),(double)*(float *)puVar2,
             param_1 + 0x2e);
  _BuildCollisionBox__5ThingFv(param_1);
  return param_1;
}


// ==== .__dt__11PieceSpriteFv @ 100890d0 ====

undefined4 * .debug::___dt__11PieceSpriteFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4f44;
    _RemoveRobotFromPlayer__13PowerGridGameFssP5RwV3d
              (DAT_100b7720,*(undefined2 *)(param_1 + 0x4d),*(undefined2 *)(param_1 + 4),0);
    ___dt__10Sprite_gdcFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__11PieceSpriteFP9WorldItem @ 10089180 ====

longlong .debug::_MakeObject__11PieceSpriteFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x14e);
  if (lVar1 != 0) {
    ___ct__11PieceSpriteFv();
  }
  return lVar1;
}


// ==== .SetOwner__11PieceSpriteFs @ 10089200 ====

void .debug::_SetOwner__11PieceSpriteFs(int param_1,undefined2 param_2)

{
  undefined4 uVar1;
  undefined2 uVar2;
  
  uVar1 = DAT_100b7720;
  _RemoveRobotFromPlayer__13PowerGridGameFssP5RwV3d
            (DAT_100b7720,*(undefined2 *)(param_1 + 0x134),*(undefined2 *)(param_1 + 0x10),0);
  *(undefined2 *)(param_1 + 0x134) = param_2;
  uVar2 = _AdjustTransferMode__11PieceSpriteFs(param_1,0x24);
  *(undefined2 *)(param_1 + 0xf6) = uVar2;
  _AddRobotToPlayer__13PowerGridGameFssP5RwV3d
            (uVar1,*(undefined2 *)(param_1 + 0x134),*(undefined2 *)(param_1 + 0x10),0);
  return;
}


// ==== .GetOwner__11PieceSpriteFv @ 100892c0 ====

undefined2 .debug::_GetOwner__11PieceSpriteFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x134);
}


// ==== .SetFrame__11PieceSpriteFss @ 10089300 ====

void .debug::_SetFrame__11PieceSpriteFss(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 uVar1;
  
  uVar1 = _AdjustTransferMode__11PieceSpriteFs(param_1,param_3);
  _SetFrame__10Sprite_gdcFss(param_1,param_2,uVar1);
  return;
}


// ==== .Robot_Robot__11PieceSpriteFP5ThingP5Thing @ 10089390 ====

undefined8 .debug::_Robot_Robot__11PieceSpriteFP5ThingP5Thing(int param_1,int param_2)

{
  bool bVar1;
  undefined *puVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  double dVar5;
  double dVar6;
  float local_90;
  float local_8c;
  float local_88;
  float local_84;
  float local_80 [2];
  float local_78;
  float local_74 [2];
  float local_6c;
  undefined4 local_68 [2];
  undefined4 local_60;
  undefined4 local_5c [2];
  undefined4 local_54;
  undefined4 local_50 [2];
  undefined4 local_48;
  undefined4 local_44 [2];
  undefined4 local_3c;
  
  puVar2 = PTR_DAT_100ab40c;
  bVar1 = false;
  _GetPosition__5ThingFP5RwV3d(param_2,local_80);
  _GetPosition__5ThingFP5RwV3d(param_1,local_74);
  _ComputeLastVelocity__11PieceSpriteFPfPf(param_2,&local_90,&local_8c);
  _ComputeLastVelocity__11PieceSpriteFPfPf(param_1,&local_88,&local_84);
  uVar4 = _AngleToTarget(local_80,local_74);
  dVar5 = (double)_AddAngle(uVar4,-(double)local_8c);
  uVar3 = _GetController__5ThingFv(param_1);
  if ((dVar5 <= (double)*(float *)(puVar2 + 0x14)) || ((double)*(float *)(puVar2 + 0x18) <= dVar5))
  {
    dVar5 = (double)_GetMass__5ThingFv(param_2);
    FUN_100a3200((double)((float)((double)local_90 * dVar5) * *(float *)(puVar2 + 0x1c)),
                 (double)local_8c,uVar3);
    bVar1 = true;
  }
  uVar3 = _AddAngle(uVar4,(double)*(float *)(puVar2 + 0x20));
  dVar5 = (double)_AddAngle(uVar3,-(double)local_84);
  if ((double)*(float *)(puVar2 + 0x14) < dVar5) {
    if (dVar5 < (double)*(float *)(puVar2 + 0x18)) goto LAB_10089514;
  }
  dVar5 = (double)_GetMass__5ThingFv(param_1);
  dVar6 = (double)((float)((double)local_88 * dVar5) * *(float *)(puVar2 + 0x1c));
  _GetController__5ThingFv(dVar5,(double)local_88,param_2);
                    /* VCALL slot 0x78: AddToScene | DoRandomMove | GetAnimationFrameCount |
                       HandleKeyDown | Refresh | StartPush */
  FUN_100a3200(dVar6,(double)local_84);
  bVar1 = true;
LAB_10089514:
  if (!bVar1) {
    _GetBoundingBox__5ThingFP5RwV3dP5RwV3d(param_2,local_68,local_5c);
    _GetBoundingBox__5ThingFP5RwV3dP5RwV3d(param_1,local_50,local_44);
    if (local_74[0] <= local_80[0]) {
      *(undefined4 *)(param_1 + 0x124) = local_68[0];
      *(undefined4 *)(param_2 + 0x118) = local_44[0];
    }
    else {
      *(undefined4 *)(param_2 + 0x124) = local_50[0];
      *(undefined4 *)(param_1 + 0x118) = local_5c[0];
    }
    if (local_6c <= local_78) {
      *(undefined4 *)(param_1 + 300) = local_60;
      *(undefined4 *)(param_2 + 0x120) = local_3c;
    }
    else {
      *(undefined4 *)(param_2 + 300) = local_48;
      *(undefined4 *)(param_1 + 0x120) = local_54;
    }
  }
  return 0;
}


// ==== .Robot_WallX__11PieceSpriteFP5ThingP5Thing @ 10089610 ====

undefined8 .debug::_Robot_WallX__11PieceSpriteFP5ThingP5Thing(int param_1,undefined8 param_2)

{
  short sVar1;
  short sVar2;
  undefined1 auStack_50 [8];
  undefined4 local_48;
  undefined1 auStack_44 [8];
  undefined4 local_3c;
  undefined1 auStack_38 [12];
  undefined1 auStack_2c [8];
  float local_24;
  undefined1 auStack_20 [8];
  float local_18;
  
  sVar1 = _GetOwner__16TwoSidedTexturedFv(param_2);
  sVar2 = _GetOwner__11PieceSpriteFv(param_1);
  if (sVar2 != sVar1) {
    _GetBoundingBox__5ThingFP5RwV3dP5RwV3d(param_2,auStack_50,auStack_44);
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_20);
    _GetPosition__5ThingFP5RwV3d(param_1,auStack_38);
    _GetPriorPosition__5ThingFP5RwV3d(param_1,auStack_2c);
    if (local_18 <= local_24) {
      *(undefined4 *)(param_1 + 0x120) = local_3c;
    }
    else {
      *(undefined4 *)(param_1 + 300) = local_48;
    }
  }
  return 0;
}


// ==== .Robot_WallZ__11PieceSpriteFP5ThingP5Thing @ 10089720 ====

undefined8 .debug::_Robot_WallZ__11PieceSpriteFP5ThingP5Thing(int param_1,undefined8 param_2)

{
  short sVar1;
  short sVar2;
  undefined4 local_50 [3];
  undefined4 local_44 [3];
  undefined1 auStack_38 [12];
  float local_2c [3];
  float local_20 [8];
  
  sVar1 = _GetOwner__16TwoSidedTexturedFv(param_2);
  sVar2 = _GetOwner__11PieceSpriteFv(param_1);
  if (sVar2 != sVar1) {
    _GetBoundingBox__5ThingFP5RwV3dP5RwV3d(param_2,local_50,local_44);
    _GetPosition__5ThingFP5RwV3d(param_2,local_20);
    _GetPosition__5ThingFP5RwV3d(param_1,auStack_38);
    _GetPriorPosition__5ThingFP5RwV3d(param_1,local_2c);
    if (local_20[0] <= local_2c[0]) {
      *(undefined4 *)(param_1 + 0x118) = local_44[0];
    }
    else {
      *(undefined4 *)(param_1 + 0x124) = local_50[0];
    }
  }
  return 0;
}


// ==== .AdjustTransferMode__11PieceSpriteFs @ 10089830 ====

ushort .debug::_AdjustTransferMode__11PieceSpriteFs(int param_1,ushort param_2)

{
  undefined2 uVar1;
  
  if (DAT_100b7720 != 0) {
                    /* VCALL slot 0x104: GetPlayerColor */
    uVar1 = FUN_100a3200(DAT_100b7720,*(undefined2 *)(param_1 + 0x134));
    *(undefined2 *)(param_1 + 0x136) = uVar1;
  }
  return *(ushort *)(param_1 + 0x136) | param_2;
}


// ==== .ResetLimits__11PieceSpriteFv @ 100898d0 ====

void .debug::_ResetLimits__11PieceSpriteFv(longlong param_1)

{
  _GetWorldLimits(param_1 + 0x118,param_1 + 0x124);
  return;
}


// ==== .SetStats__11PieceSpriteFfssff @ 10089930 ====

void .debug::_SetStats__11PieceSpriteFfssff
               (double param_1,double param_2,double param_3,int param_4,undefined8 param_5,
               undefined2 param_6,undefined2 param_7)

{
  *(float *)(param_4 + 0x138) = (float)param_1;
  *(undefined2 *)(param_4 + 0x13c) = param_6;
  *(undefined2 *)(param_4 + 0x13e) = param_7;
  *(float *)(param_4 + 0x140) = (float)param_2;
  *(float *)(param_4 + 0x144) = (float)param_3;
  *(undefined2 *)(param_4 + 0x148) = param_7;
  return;
}


// ==== .GetGears__11PieceSpriteFv @ 10089980 ====

double .debug::_GetGears__11PieceSpriteFv(int param_1)

{
  return (double)*(float *)(param_1 + 0x138);
}


// ==== .SetColor__11PieceSpriteFs @ 100899c0 ====

void .debug::_SetColor__11PieceSpriteFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x136) = param_2;
  return;
}


// ==== .GetColor__11PieceSpriteFv @ 10089a00 ====

undefined2 .debug::_GetColor__11PieceSpriteFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x136);
}


// ==== .RemovePieces__11PieceSpriteFs @ 10089a40 ====

void .debug::_RemovePieces__11PieceSpriteFs(undefined2 param_1)

{
  if (DAT_100b7660 != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(DAT_100b7660,PTR_PTR_100aaf50,param_1);
  }
  return;
}


// ==== .RemovePiece__11PieceSpriteFll @ 10089ac0 ====

undefined8 .debug::_RemovePiece__11PieceSpriteFll(int param_1,short param_2)

{
  short sVar1;
  
  if ((((param_1 != 0) && (sVar1 = _GetObjectID__9GDCObjectFv(), sVar1 != -1)) &&
      (*(short *)(param_1 + 4) == 0x9f)) &&
     ((*(short *)(param_1 + 0x134) == param_2 && (_UseThing__5ThingFUc(param_1,0), param_1 != 0))))
  {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(param_1,1);
  }
  return 0;
}


// ==== .Bullet_Piece__11PieceSpriteFP5ThingP5Thing @ 10089b90 ====

undefined8 .debug::_Bullet_Piece__11PieceSpriteFP5ThingP5Thing(undefined8 param_1,ulonglong param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  char cVar8;
  short sVar6;
  short sVar7;
  char cVar9;
  ulonglong uVar5;
  int local_4c;
  
  cVar9 = '\0';
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
  uVar3 = FUN_100a3200();
                    /* VCALL slot 0x90: ExplodePiece | FindClearBackwardDirection | GetMousePosition
                       | GetShooterID | InitDefaultMap | SetTextTraits */
  uVar4 = FUN_100a3200(param_1);
  iVar2 = local_4c;
  cVar8 = _ValidateObjectID__FP9GDCObjects(uVar3,uVar4);
  if (cVar8 != '\0') {
    sVar6 = _GetOwner__11PieceSpriteFv(uVar3);
    sVar7 = _GetOwner__11PieceSpriteFv(param_2);
    if (sVar6 != sVar7) {
      uVar1 = *(undefined4 *)(iVar2 + 0x5350);
      iVar2 = *(int *)(iVar2 + 0x53f4);
      uVar3 = _GetWeapons__11PieceSpriteFv(uVar3);
      if (iVar2 == 0) {
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
        cVar9 = FUN_100a3200(param_2,-(short)uVar3);
      }
      else {
        cVar8 = _IsMasterNode__7NetGameFv(iVar2);
        if (cVar8 != '\0') {
          uVar4 = _GetObjectID__9GDCObjectFv(param_2);
          if (sVar7 == 1) {
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
            cVar9 = FUN_100a3200(param_2,-(short)uVar3);
            uVar3 = _GetCurrentArmor__11PieceSpriteFv(param_2);
            _SendDamageToolBotMessage__12GridzNetGameFss(iVar2,uVar4,uVar3);
          }
          else {
            _SendHitToolBotMessage__12GridzNetGameFss(iVar2,uVar4,uVar3);
          }
        }
      }
      if (cVar9 != '\0') {
                    /* VCALL slot 0x90: ExplodePiece | FindClearBackwardDirection | GetMousePosition
                       | GetShooterID | InitDefaultMap | SetTextTraits */
        FUN_100a3200(param_2);
        uVar3 = _GetType__5ThingFv(param_2);
        uVar3 = _GetRobotDestroySound__13PowerGridGameFs(uVar1,uVar3);
        _StartSoundEffectIfInScene__11SoundSystemFsP5Thing
                  (*(undefined4 *)(local_4c + 0x5354),uVar3,param_2);
        _UseThing__5ThingFUc(param_2,0);
        if ((param_2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
          FUN_100a3200(param_2,1);
        }
      }
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(param_1,0x452);
      uVar5 = _GetController__5ThingFv(param_1);
      if ((uVar5 & 0xffffffff) != 0) {
        _SetDistanceTimer__16BulletControllerFs(uVar5,0);
      }
    }
  }
  return 0;
}


// ==== .zProject__11PieceSpriteFP6Camera @ 10089e00 ====

void .debug::_zProject__11PieceSpriteFP6Camera(void)

{
  return;
}


// ==== .AddToScene__11PieceSpriteFP6Camera @ 10089e40 ====

void .debug::_AddToScene__11PieceSpriteFP6Camera(int param_1,undefined8 param_2)

{
  int iVar1;
  char cVar4;
  undefined8 uVar2;
  ulonglong uVar3;
  double dVar5;
  int local_7c;
  undefined1 local_50 [4];
  undefined1 local_4c [2];
  undefined1 local_4a [10];
  undefined2 local_40;
  undefined2 local_3e;
  undefined2 local_3c;
  undefined2 local_3a;
  longlong local_38;
  longlong local_30;
  
  if (DAT_100b8abc != 0) {
                    /* VCALL slot 0xb0: IsLocationVisible | Show | StartGame */
    cVar4 = FUN_100a3200((double)*(float *)(param_1 + 100),(double)*(float *)(param_1 + 0x6c));
    if ((cVar4 != '\0') && (*(int *)(param_1 + 0xf2) != 0)) {
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
      uVar2 = FUN_100a3200(param_2);
      iVar1 = local_7c;
      dVar5 = (double)_GetScale__6CameraFf((double)*(float *)(param_1 + 0x84),param_2);
      if ((double)*(float *)(*(int *)(iVar1 + -0x6fc4) + 4) < dVar5) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(uVar2,local_50);
        local_38 = (longlong)
                   (int)((double)(*(float *)(param_1 + 0x7c) * *(float *)(local_7c + 0x5394)) /
                        dVar5);
        local_30 = (longlong)
                   (int)((double)(*(float *)(param_1 + 0x80) * *(float *)(local_7c + 0x5390)) /
                        dVar5);
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
        uVar3 = FUN_100a3200(uVar2,*(undefined2 *)(param_1 + 0xfc));
        *(int *)(param_1 + 0xf8) = (int)uVar3;
        if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
          FUN_100a3200(uVar3,local_4a,local_4c);
          if ((*(char *)(param_1 + 0x14a) != '\0') && (*(int *)(local_7c + 0x66fc) != 0)) {
            local_40 = *(undefined2 *)(param_1 + 0x10c);
            local_3e = *(undefined2 *)(param_1 + 0x10e);
            local_3c = *(undefined2 *)(param_1 + 0x110);
            local_3a = *(undefined2 *)(param_1 + 0x112);
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
            FUN_100a3200(dVar5,*(int *)(local_7c + 0x66fc),*(undefined4 *)(param_1 + 0xf8),
                         *(undefined2 *)(param_1 + 0xf6),(undefined2 *)(local_7c + 0x66f8),
                         *(undefined2 *)(local_7c + 0x66f8),*(undefined1 *)(param_1 + 0x116),
                         *(undefined1 *)(param_1 + 0x117),0x11);
          }
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
          FUN_100a3200(dVar5,*(undefined4 *)(param_1 + 0xf2),*(undefined4 *)(param_1 + 0xf8),
                       *(undefined2 *)(param_1 + 0xf6));
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
          FUN_100a3200(*(undefined4 *)(local_7c + 0x5350),param_1,param_1 + 0x10c);
        }
      }
    }
  }
  return;
}


// ==== .SetSelect__11PieceSpriteFUc @ 1008a0f0 ====

void .debug::_SetSelect__11PieceSpriteFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x14a) = param_2;
  return;
}


// ==== .SetSelectionImage__11PieceSpriteFP9AnimWorld @ 1008a130 ====

void .debug::_SetSelectionImage__11PieceSpriteFP9AnimWorld(undefined4 param_1)

{
  DAT_100b8acc = param_1;
  return;
}


// ==== .SetSelectionFrame__11PieceSpriteFUl @ 1008a180 ====

void .debug::_SetSelectionFrame__11PieceSpriteFUl(undefined8 param_1)

{
  undefined1 uStack_10;
  undefined1 auStack_f [15];
  
  if (DAT_100b8acc != 0) {
    _ChangeFrame__9AnimWorldFPsfsPUcPUcUl
              ((double)*(float *)(PTR_DAT_100ab40c + 4),DAT_100b8acc,&DAT_100b8ac8,PTR_DAT_100ab40c,
               0,auStack_f,&uStack_10,param_1);
  }
  return;
}


// ==== .UnselectPiece__11PieceSpriteFll @ 1008a210 ====

undefined8 .debug::_UnselectPiece__11PieceSpriteFll(undefined8 param_1)

{
  if ((int)param_1 != 0) {
    _SetSelect__11PieceSpriteFUc(param_1,0);
  }
  return 0;
}


// ==== .GetCommandNumber__11PieceSpriteFv @ 1008a280 ====

undefined2 .debug::_GetCommandNumber__11PieceSpriteFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x14c);
}


// ==== .SetCommandNumber__11PieceSpriteFs @ 1008a2c0 ====

void .debug::_SetCommandNumber__11PieceSpriteFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x14c) = param_2;
  return;
}


// ==== .CheckPieceState__11PieceSpriteFll @ 1008a300 ====

undefined8 .debug::_CheckPieceState__11PieceSpriteFll(undefined8 param_1,undefined2 param_2)

{
  ulonglong uVar1;
  
  if ((int)param_1 != 0) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
    FUN_100a3200(param_1,param_2);
    uVar1 = _GetController__5ThingFv(param_1);
    if ((uVar1 & 0xffffffff) != 0) {
      _NetCheckState__21RobotWorkerControllerFs(uVar1,param_2);
    }
  }
  return 0;
}


// ==== .VerifyPiece__11PieceSpriteFll @ 1008a3b0 ====

undefined8 .debug::_VerifyPiece__11PieceSpriteFll(longlong param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  undefined2 uVar3;
  short sVar4;
  int iVar2;
  undefined1 auStack_20 [32];
  
  ppuVar1 = &_toc;
  if (param_1 != 0) {
    uVar3 = _GetObjectID__9GDCObjectFv();
    sVar4 = _GetFromKey__15KeyedCollectionFUlPl(param_2,uVar3,auStack_20);
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
    if ((sVar4 == -1) && (iVar2 = FUN_100a3200(param_2,ppuVar1[-0x1e49],param_1), iVar2 != -1)) {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
      FUN_100a3200(param_2,0);
    }
  }
  return 0;
}


// ==== .GetSelect__11PieceSpriteFv @ 1008a490 ====

undefined1 .debug::_GetSelect__11PieceSpriteFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x14a);
}


// ==== .ApplyDamage__11PieceSpriteFs @ 1008a4d0 ====

undefined8 .debug::_ApplyDamage__11PieceSpriteFs(int param_1,short param_2)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  *(short *)(param_1 + 0x148) = *(short *)(param_1 + 0x148) + param_2;
  if (param_2 < 1) {
    if (*(short *)(param_1 + 0x148) < 1) {
      *(undefined2 *)(param_1 + 0x148) = 0xffff;
      uVar1 = 1;
    }
  }
  else if (*(short *)(param_1 + 0x13e) < *(short *)(param_1 + 0x148)) {
    *(short *)(param_1 + 0x148) = *(short *)(param_1 + 0x13e);
  }
  return uVar1;
}


// ==== .GetWeapons__11PieceSpriteFv @ 1008a550 ====

undefined2 .debug::_GetWeapons__11PieceSpriteFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x13c);
}


// ==== .IsDamaged__11PieceSpriteFv @ 1008a590 ====

bool .debug::_IsDamaged__11PieceSpriteFv(int param_1)

{
  return *(short *)(param_1 + 0x148) < *(short *)(param_1 + 0x13e);
}


// ==== .ExplodePiece__11PieceSpriteFv @ 1008a5e0 ====

void .debug::_ExplodePiece__11PieceSpriteFv(int param_1)

{
  _Spark__11TrailSpriteFP5Thing();
  _ThrowSpark__11TrailSpriteFP5Things(param_1,*(undefined2 *)(param_1 + 0xf6));
  _ThrowSpark__11TrailSpriteFP5Things(param_1,*(undefined2 *)(param_1 + 0xf6));
  _ThrowSpark__11TrailSpriteFP5Things(param_1,*(undefined2 *)(param_1 + 0xf6));
  _ThrowPart__11TrailSpriteFP5Things(param_1,*(undefined2 *)(param_1 + 0xf6));
  _ThrowPart__11TrailSpriteFP5Things(param_1,*(undefined2 *)(param_1 + 0xf6));
  _ThrowPart__11TrailSpriteFP5Things(param_1,*(undefined2 *)(param_1 + 0xf6));
  return;
}


// ==== .Turn__11PieceSpriteFs @ 1008a6a0 ====

void .debug::_Turn__11PieceSpriteFs(int param_1,short param_2)

{
  if (param_2 != 0) {
    _RotateBy__5ThingFfff
              ((double)*(float *)(PTR_DAT_100ab40c + 4),
               (double)(*(float *)(PTR_DAT_100ab40c + 0x2c) * *(float *)(param_1 + 0x138) *
                       (float)((double)CONCAT44(0x43300000,(int)param_2 ^ 0x80000000) -
                              *(double *)(PTR_DAT_100ab408 + 8))),
               (double)*(float *)(PTR_DAT_100ab40c + 4));
  }
  return;
}


// ==== .ComputeLastVelocity__11PieceSpriteFPfPf @ 1008a740 ====

void .debug::_ComputeLastVelocity__11PieceSpriteFPfPf
               (longlong param_1,float *param_2,float *param_3)

{
  undefined **ppuVar1;
  int iVar2;
  double dVar3;
  
  ppuVar1 = &_toc;
  iVar2 = _GetTimePassed__10ControllerFv();
  dVar3 = (double)_GetDistanceTo(param_1 + 0x88,param_1 + 100);
  if (iVar2 == 0) {
    *param_2 = *(float *)(ppuVar1[-0x1bf1] + 4);
  }
  else {
    *param_2 = (float)dVar3 /
               (float)((double)CONCAT44(0x43300000,iVar2) - *(double *)ppuVar1[-0x1bf2]);
  }
  dVar3 = (double)_AngleToTarget(param_1 + 0x88,param_1 + 100);
  *param_3 = (float)dVar3;
  return;
}


// ==== .StopPiece__11PieceSpriteFll @ 1008a840 ====

undefined8 .debug::_StopPiece__11PieceSpriteFll(undefined8 param_1)

{
  short sVar1;
  
  sVar1 = _GetObjectID__9GDCObjectFv();
  if (((sVar1 != -1) && (sVar1 = _GetType__5ThingFv(param_1), 0x27 < sVar1)) && (sVar1 < 0x37)) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
    FUN_100a3200(param_1,0x853);
  }
  return 0;
}


// ==== .AdjustLimitsForCurrentTile__11PieceSpriteFv @ 1008a8f0 ====

void .debug::_AdjustLimitsForCurrentTile__11PieceSpriteFv(int param_1)

{
  short sVar1;
  short local_30;
  short local_2e;
  float local_2c [2];
  float local_24;
  float local_20 [2];
  float local_18;
  
  _World2Tile(param_1 + 100,&local_30,&local_2e);
  sVar1 = _GetTileOwner__5BoardFll(DAT_100b8abc,local_30,local_2e);
  if (*(short *)(param_1 + 0x134) == sVar1) {
    _TileCorner2World(local_30,local_2e,local_2c);
    _TileCorner2World(local_30 + 1,local_2e + 1,local_20);
    sVar1 = _GetTileOwner__5BoardFll(DAT_100b8abc,local_30,(longlong)local_2e + -1);
    if ((sVar1 != *(short *)(param_1 + 0x134)) && (sVar1 != 0)) {
      if (*(float *)(param_1 + 0x120) < local_24) {
        *(float *)(param_1 + 0x120) = local_24;
      }
    }
    sVar1 = _GetTileOwner__5BoardFll(DAT_100b8abc,local_30,(longlong)local_2e + 1);
    if ((sVar1 != *(short *)(param_1 + 0x134)) && (sVar1 != 0)) {
      if (local_18 < *(float *)(param_1 + 300)) {
        *(float *)(param_1 + 300) = local_18;
      }
    }
    sVar1 = _GetTileOwner__5BoardFll(DAT_100b8abc,(longlong)local_30 + -1,local_2e);
    if ((sVar1 != *(short *)(param_1 + 0x134)) && (sVar1 != 0)) {
      if (*(float *)(param_1 + 0x118) < local_2c[0]) {
        *(float *)(param_1 + 0x118) = local_2c[0];
      }
    }
    sVar1 = _GetTileOwner__5BoardFll(DAT_100b8abc,(longlong)local_30 + 1,local_2e);
    if (((sVar1 != *(short *)(param_1 + 0x134)) && (sVar1 != 0)) &&
       (local_20[0] < *(float *)(param_1 + 0x124))) {
      *(float *)(param_1 + 0x124) = local_20[0];
    }
  }
  return;
}


// ==== .SetWeapons__11PieceSpriteFs @ 1008aaf0 ====

void .debug::_SetWeapons__11PieceSpriteFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x13c) = param_2;
  return;
}


// ==== .Robot_Boomer__11PieceSpriteFP5ThingP5Thing @ 1008ab30 ====

void .debug::_Robot_Boomer__11PieceSpriteFP5ThingP5Thing(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  short sVar2;
  
  sVar1 = _GetOwner__11PieceSpriteFv(param_2);
  sVar2 = _GetOwner__11PieceSpriteFv(param_1);
  if (sVar2 != sVar1) {
    _GetController__5ThingFv(param_2);
    _DoBoom__21BoomerRobotControllerFv();
  }
  _Robot_Robot__11PieceSpriteFP5ThingP5Thing(param_1,param_2);
  return;
}


// ==== .Striker_Boomer__11PieceSpriteFP5ThingP5Thing @ 1008abf0 ====

void .debug::_Striker_Boomer__11PieceSpriteFP5ThingP5Thing(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  short sVar2;
  
  sVar1 = _GetOwner__11PieceSpriteFv(param_2);
  sVar2 = _GetOwner__11PieceSpriteFv(param_1);
  if (sVar2 != sVar1) {
    _GetController__5ThingFv(param_2);
    _DoBoom__21BoomerRobotControllerFv();
  }
  _Striker_Robot__13PowerGridGameFP5ThingP5Thing(param_1,param_2);
  return;
}


// ==== .Boomer_Boomer__11PieceSpriteFP5ThingP5Thing @ 1008acb0 ====

undefined8 .debug::_Boomer_Boomer__11PieceSpriteFP5ThingP5Thing(ulonglong param_1,ulonglong param_2)

{
  undefined8 uVar1;
  short sVar2;
  short sVar3;
  
  uVar1 = 0;
  if ((param_2 & 0xffffffff) < (param_1 & 0xffffffff)) {
    sVar2 = _GetOwner__11PieceSpriteFv(param_2);
    sVar3 = _GetOwner__11PieceSpriteFv(param_1);
    if (sVar3 != sVar2) {
      _GetController__5ThingFv(param_1);
      _DoBoom__21BoomerRobotControllerFv();
      _GetController__5ThingFv(param_2);
      _DoBoom__21BoomerRobotControllerFv();
    }
    uVar1 = _Robot_Robot__11PieceSpriteFP5ThingP5Thing(param_1,param_2);
  }
  return uVar1;
}


// ==== .Boomer_Robot__11PieceSpriteFP5ThingP5Thing @ 1008ad90 ====

void .debug::_Boomer_Robot__11PieceSpriteFP5ThingP5Thing(undefined8 param_1,undefined8 param_2)

{
  _Robot_Boomer__11PieceSpriteFP5ThingP5Thing(param_2,param_1);
  return;
}


// ==== .Robot_Robot_SameType__11PieceSpriteFP5ThingP5Thing @ 1008ae00 ====

undefined8
.debug::_Robot_Robot_SameType__11PieceSpriteFP5ThingP5Thing(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  short sVar2;
  undefined8 uVar3;
  
  uVar3 = 0;
  sVar1 = _GetObjectID__9GDCObjectFv();
  sVar2 = _GetObjectID__9GDCObjectFv(param_2);
  if (sVar1 < sVar2) {
    uVar3 = _Robot_Robot__11PieceSpriteFP5ThingP5Thing(param_1,param_2);
  }
  return uVar3;
}


// ==== .SetCurrentArmor__11PieceSpriteFs @ 1008aed0 ====

void .debug::_SetCurrentArmor__11PieceSpriteFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x148) = param_2;
  return;
}


// ==== .GetCurrentArmor__11PieceSpriteFv @ 1008af10 ====

undefined2 .debug::_GetCurrentArmor__11PieceSpriteFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x148);
}


// ==== .GetArmor__11PieceSpriteFv @ 1008af50 ====

undefined2 .debug::_GetArmor__11PieceSpriteFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x13e);
}
