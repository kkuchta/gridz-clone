// ==== .__ct__17MissileControllerFv @ 10070260 ====

undefined4 * .debug::___ct__17MissileControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0x506;
  *(undefined2 *)(param_1 + 1) = 0x3c;
  *(undefined1 *)(param_1 + 0x2c) = 0;
  return param_1;
}


// ==== .__dt__17MissileControllerFv @ 100702e0 ====

undefined4 * .debug::___dt__17MissileControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b37e8;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__17MissileControllerFP5Thing @ 10070380 ====

undefined8 .debug::_PrivateChange__17MissileControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  short sVar2;
  undefined8 uVar3;
  
  ppuVar1 = &_toc;
  uVar3 = 0;
  _CheckTarget__16FollowControllerFv();
  if (*(int *)(param_1 + 0x7e) != 0) {
    if (0 < *(short *)(param_1 + 0xae)) {
      sVar2 = *(short *)(param_1 + 0xae) - (short)ppuVar1[0x19a3];
      *(short *)(param_1 + 0xae) = sVar2;
      if (sVar2 < 0) {
        *(undefined2 *)(param_1 + 0xae) = 0;
      }
    }
    _HomeIn__17MissileControllerFP5Thing(param_1,param_2);
    uVar3 = 1;
  }
  return uVar3;
}


// ==== .HomeIn__17MissileControllerFP5Thing @ 10070460 ====

void .debug::_HomeIn__17MissileControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined *puVar1;
  undefined **ppuVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  undefined **local_8c;
  undefined1 auStack_60 [4];
  float local_5c;
  undefined1 auStack_54 [4];
  float local_50;
  float local_48 [2];
  float local_40;
  undefined1 auStack_3c [4];
  float local_38;
  
  puVar1 = PTR_DAT_100ab314;
  ppuVar2 = &_toc;
  _CheckTarget__16FollowControllerFv();
  if (*(int *)(param_1 + 0x7e) != 0) {
    if (*(short *)(param_1 + 0xae) < 0x23b) {
      _GetMaxRotation__5ThingFv(*(undefined4 *)(param_1 + 0xc));
      _GetPosition__5ThingFP5RwV3d(param_2,auStack_60);
      _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0x7e),auStack_54);
      dVar5 = (double)(float)((double)local_50 - (double)(*(float *)puVar1 + local_5c));
      if (*(short *)(param_1 + 0xae) < 1) {
        _ImpetusTo__5ThingFfffUc
                  ((double)*(float *)(puVar1 + 4),(double)*(float *)(puVar1 + 8),
                   (double)*(float *)(puVar1 + 0xc),param_2);
      }
      else {
        _GetRotation__5ThingFP5RwV3d((double)local_50,param_2,auStack_3c);
        _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(auStack_54,auStack_60,local_48);
        if (*(float *)(puVar1 + 4) != local_40) {
          dVar3 = .glue::atan((double)(local_48[0] / local_40));
          ppuVar2 = local_8c;
          dVar3 = (double)_AddAngle((double)((float)dVar3 * *(float *)(puVar1 + 0x10)),
                                    (double)*(float *)(puVar1 + 4));
          if (*(float *)(puVar1 + 4) < local_40) {
            dVar3 = (double)_AddAngle(dVar3,(double)*(float *)(puVar1 + 0x14));
          }
          *(float *)(param_1 + 0xaa) = (float)dVar3;
          dVar3 = (double)_AddAngle(dVar3,-(double)local_38);
          if ((double)*(float *)(puVar1 + 0x14) <= dVar3) {
            dVar3 = (double)(float)(dVar3 - (double)*(float *)(puVar1 + 0x18));
          }
          dVar3 = (double)(float)(dVar3 * (double)*(float *)(puVar1 + 0x1c));
          _RotateBy__5ThingFfff
                    ((double)*(float *)(puVar1 + 4),dVar3,(double)*(float *)(puVar1 + 4),param_2);
          *(float *)(param_1 + 0xa6) = (float)dVar3;
        }
        dVar3 = (double)*(float *)puVar1;
        dVar4 = (double)_VectorMagnitude__FP5RwV3d(local_48);
        dVar4 = (double)((float)dVar4 /
                        (float)((double)CONCAT44(0x43300000,DAT_100b8a5c) -
                               *(double *)ppuVar2[-0x1c30]));
        if (dVar4 < dVar3) {
          dVar3 = dVar4;
        }
        _ImpetusTo__5ThingFfffUc
                  ((double)*(float *)(puVar1 + 4),
                   (double)(float)(dVar5 / (double)*(float *)(puVar1 + 0x20)),-dVar3,param_2);
      }
    }
    else {
      _ImpetusTo__5ThingFfffUc
                ((double)*(float *)(puVar1 + 4),
                 (double)(((float)((double)CONCAT44(0x43300000,
                                                    (int)*(short *)(param_1 + 0xae) - 0x23aU ^
                                                    0x80000000) - *(double *)(ppuVar2[-0x1c30] + 8))
                          / *(float *)(puVar1 + 0x24)) / *(float *)(puVar1 + 0x28)),
                 (double)*(float *)(puVar1 + 0xc),param_2);
    }
  }
  _Smoke__11TrailSpriteFP5Things(*(undefined4 *)(param_1 + 0xc),(short)DAT_100b8a5c);
  return;
}


// ==== .DoMethod__17MissileControllerFUlUl @ 10070730 ====

void .debug::_DoMethod__17MissileControllerFUlUl(int param_1,int param_2)

{
  float fVar1;
  undefined *puVar2;
  
  puVar2 = PTR_DAT_100ab314;
  if (param_2 == 0x2be) {
    _MoveBy__5ThingFfffUc
              ((double)*(float *)(PTR_DAT_100ab314 + 4),(double)*(float *)(PTR_DAT_100ab314 + 8),
               (double)*(float *)(PTR_DAT_100ab314 + 4),*(undefined4 *)(param_1 + 0xc));
    _ImpetusTo__5ThingFfffUc
              ((double)*(float *)(puVar2 + 4),(double)*(float *)(puVar2 + 0x30),
               (double)*(float *)(puVar2 + 4),*(undefined4 *)(param_1 + 0xc));
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0);
    _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0xc));
    _SetType__5ThingFs(*(undefined4 *)(param_1 + 0xc),0x15);
    return;
  }
  if (param_2 < 0x2be) {
    if (param_2 == 700) {
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
      FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc));
      return;
    }
    if (699 < param_2) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b7724,14000);
      fVar1 = *(float *)(puVar2 + 0x2c);
      *(undefined2 *)(param_1 + 0xae) = 600;
      _MoveBy__5ThingFfffUc
                ((double)fVar1,(double)fVar1,(double)*(float *)(puVar2 + 4),
                 *(undefined4 *)(param_1 + 0xc));
      _ImpetusBy__5ThingFfffUc
                ((double)*(float *)(puVar2 + 4),(double)*(float *)(puVar2 + 4),
                 (double)*(float *)(puVar2 + 0xc),*(undefined4 *)(param_1 + 0xc));
      _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0xc));
      _SetType__5ThingFs(*(undefined4 *)(param_1 + 0xc),0x14);
      return;
    }
  }
  else {
    if (param_2 == 0x2c0) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b7724,0x3a9b);
      _DoExplode__17MissileControllerFv(param_1);
      return;
    }
    if (param_2 < 0x2c0) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b7724,0x3a9a);
      _DoExplode__17MissileControllerFv(param_1);
      return;
    }
  }
  _DoMethod__10ControllerFUlUl(param_1);
  return;
}


// ==== .RecycleMissile__17MissileControllerFP5Thing @ 10070930 ====

void .debug::_RecycleMissile__17MissileControllerFP5Thing(undefined8 param_1,undefined8 param_2)

{
                    /* VCALL slot 0x84: DrawInsideLayer | FindClearDirection | FindSurfaceHeight |
                       HandleISpEvent | LoadArtPieces | NilShooter | PrivateBuildCurrentViewMatrix |
                       SaveFontInfo | SetOwner | zSetPointValue */
  FUN_100a3200(param_2);
  _SetType__5ThingFs(param_2,0x14);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
  FUN_100a3200(param_2,0x44c);
  _UseThing__5ThingFUc(param_2,0);
  return;
}


// ==== .DoExplode__17MissileControllerFv @ 100709f0 ====

void .debug::_DoExplode__17MissileControllerFv(int param_1)

{
  undefined *puVar1;
  double dVar2;
  
  puVar1 = PTR_DAT_100ab314;
  _SetType__5ThingFs(*(undefined4 *)(param_1 + 0xc),0);
  dVar2 = (double)*(float *)(puVar1 + 4);
  _ImpetusTo__5ThingFfffUc(dVar2,dVar2,dVar2,*(undefined4 *)(param_1 + 0xc));
  _NilTarget__16FollowControllerFv(param_1);
  return;
}


// ==== .DrawDebugInfo__17MissileControllerFP6Window @ 10070a90 ====

void .debug::_DrawDebugInfo__17MissileControllerFP6Window(int param_1,undefined8 param_2)

{
  undefined4 local_12c;
  undefined1 auStack_110 [272];
  
  _DrawDebugString__6WindowFPc(param_2,s_Missile_Info__100b383c);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0xa6) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b384a,s_Angle_Between_100b3856,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0xa6) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0xaa) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b384a,s_Target_Angle_100b3864,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0xaa) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  return;
}
