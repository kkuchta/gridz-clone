// ==== .__ct__11TrailSpriteFv @ 10087240 ====

int * .debug::___ct__11TrailSpriteFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10Sprite_gdcFv();
  *param_1 = (int)(ppuVar1 + 0xa98);
  *(undefined2 *)(param_1 + 1) = 0xae;
  *(undefined2 *)(param_1 + 4) = 1;
  *(undefined2 *)((int)param_1 + 0x10a) = 0x11;
  return param_1;
}


// ==== .__dt__11TrailSpriteFv @ 100872c0 ====

undefined4 * .debug::___dt__11TrailSpriteFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4e30;
    ___dt__10Sprite_gdcFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .DisposeTrails__11TrailSpriteFv @ 10087350 ====

void .debug::_DisposeTrails__11TrailSpriteFv(void)

{
  if (DAT_100b8ac4 != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(DAT_100b8ac4,PTR_PTR_100aa8e0,0);
    if (DAT_100b8ac4 != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(DAT_100b8ac4,1);
    }
    DAT_100b8ac4 = 0;
  }
  return;
}


// ==== .Init__11TrailSpriteFv @ 10087400 ====

void .debug::_Init__11TrailSpriteFv(int param_1)

{
  ulonglong uVar1;
  
  *(undefined2 *)(param_1 + 0x12) = 0xffff;
  _Init__10BackgroundFv();
  if (DAT_100b8ac4 == 0) {
    uVar1 = FUN_1009c350(0x1c);
    if (uVar1 != 0) {
      ___ct__14Collection_gdcFv();
    }
    DAT_100b8ac4 = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1,100);
    }
  }
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(DAT_100b8ac4,param_1);
  *(undefined2 *)(param_1 + 0x12) = 1;
  return;
}


// ==== .PrivateUseThing__11TrailSpriteFUc @ 100874e0 ====

void .debug::_PrivateUseThing__11TrailSpriteFUc(int param_1,char param_2)

{
  if (param_2 == '\0') {
    if (*(short *)(param_1 + 0x10) == 1) {
      if (DAT_100b8ac4 == 0) {
        if (param_1 != 0) {
                    /* VCALL slot 0x8: __dt */
          FUN_100a3200(param_1,1);
        }
      }
      else {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200(DAT_100b8ac4,param_1);
        *(undefined2 *)(param_1 + 0x10) = 0;
      }
    }
  }
  else {
    *(undefined2 *)(param_1 + 0x10) = 1;
  }
  return;
}


// ==== .Fire__11TrailSpriteFP5Thing @ 100875b0 ====

undefined4 .debug::_Fire__11TrailSpriteFP5Thing(undefined8 param_1)

{
  undefined *puVar1;
  longlong lVar2;
  short sVar5;
  uint uVar4;
  short sVar6;
  undefined8 uVar3;
  undefined4 uVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  int local_9c;
  undefined4 local_70;
  float local_6c;
  float local_68;
  float local_64;
  
  puVar1 = PTR_DAT_100ab3f8;
  uVar7 = 0;
  if (DAT_100b8ac4 != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    lVar2 = FUN_100a3200();
    if (0 < lVar2) {
      _Get__14Collection_gdcFlPl(DAT_100b8ac4,lVar2 + -1,&local_70);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b8ac4,lVar2 + -1);
      _UseThing__5ThingFUc(local_70,1);
      sVar5 = _GetRandom(6);
      uVar4 = _GetRandom(6);
      sVar6 = _GetRandom(6);
      dVar10 = **(double **)(local_9c + -0x6fdc);
      dVar8 = (double)(float)((double)CONCAT44(0x43300000,uVar4 & 0xffff) -
                             (*(double **)(local_9c + -0x6fdc))[1]);
      dVar11 = (double)*(float *)puVar1;
      dVar9 = (double)(float)((double)CONCAT44(0x43300000,(int)sVar5 ^ 0x80000000) - dVar10);
      dVar13 = (double)(float)(dVar11 * dVar8 + (double)*(float *)(puVar1 + 4));
      dVar12 = (double)(float)(dVar11 * dVar9);
      dVar14 = (double)(float)(dVar11 * (double)(float)((double)CONCAT44(0x43300000,
                                                                         (int)sVar6 ^ 0x80000000) -
                                                       dVar10));
      _GetPosition__5ThingFP5RwV3d(dVar8,dVar9,dVar10,dVar11,param_1,&local_6c);
      _MoveTo__5ThingFfff((double)(float)((double)local_6c + dVar12),
                          (double)(float)((double)local_68 + dVar13),
                          (double)(float)((double)local_64 + dVar14),local_70);
      dVar8 = (double)*(float *)(puVar1 + 8);
      _ImpetusTo__5ThingFfffUc(dVar8,dVar8,dVar8,local_70);
      uVar3 = _GetController__5ThingFv(local_70);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar3,param_1);
      _SetTicks__15TrailControllerFs(uVar3,0);
      _SetFollowDistance__16FollowControllerFfff(dVar12,dVar13,dVar14,uVar3);
      _UseGravity__15TrailControllerFUc(uVar3,0);
      _BuildCollisionBox__5ThingFv(local_70);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(local_70,0x6a4);
      uVar7 = local_70;
    }
  }
  return uVar7;
}


// ==== .Smoke__11TrailSpriteFP5Things @ 10087800 ====

undefined4 .debug::_Smoke__11TrailSpriteFP5Things(undefined8 param_1,short param_2)

{
  float fVar1;
  int iVar2;
  longlong lVar3;
  undefined8 uVar4;
  undefined4 uVar5;
  longlong lVar6;
  int local_8c;
  undefined4 local_60;
  undefined1 auStack_5c [12];
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  
  uVar5 = 0;
  if (DAT_100b8ac4 != 0) {
    _GetPosition__5ThingFP5RwV3d(param_1,auStack_5c);
    _GetPriorPosition__5ThingFP5RwV3d(param_1,&local_50);
    _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(auStack_5c,&local_50,&local_44);
    lVar6 = 0;
    while( true ) {
      if (param_2 <= (short)lVar6) break;
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
      lVar3 = FUN_100a3200();
      if (0 < lVar3) {
        _Get__14Collection_gdcFlPl(DAT_100b8ac4,lVar3 + -1,&local_60);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
        FUN_100a3200(DAT_100b8ac4,lVar3 + -1);
        iVar2 = local_8c;
        _UseThing__5ThingFUc(local_60,1);
        fVar1 = (float)((double)CONCAT44(0x43300000,(int)(short)lVar6 ^ 0x80000000) -
                       **(double **)(iVar2 + -0x6fdc)) /
                (float)((double)CONCAT44(0x43300000,(int)param_2 ^ 0x80000000) -
                       **(double **)(iVar2 + -0x6fdc));
        _MoveTo__5ThingFfff((double)(local_44 * fVar1 + local_50),
                            (double)(local_40 * fVar1 + local_4c),
                            (double)(local_3c * fVar1 + local_48),local_60);
        _BuildCollisionBox__5ThingFv(local_60);
        uVar4 = _GetController__5ThingFv(local_60);
        _SetTicks__15TrailControllerFs(uVar4,lVar6);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(local_60,0x6a6);
        uVar5 = local_60;
      }
      lVar6 = lVar6 + 1;
    }
  }
  return uVar5;
}


// ==== .SmokeUp__11TrailSpriteFP5Thing @ 100879d0 ====

undefined4 .debug::_SmokeUp__11TrailSpriteFP5Thing(undefined8 param_1)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined4 uVar3;
  int local_4c;
  undefined4 local_20;
  float local_1c;
  float local_18;
  float local_14;
  
  uVar3 = 0;
  if (DAT_100b8ac4 != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    lVar1 = FUN_100a3200();
    if (0 < lVar1) {
      _Get__14Collection_gdcFlPl(DAT_100b8ac4,lVar1 + -1,&local_20);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b8ac4,lVar1 + -1);
      _UseThing__5ThingFUc(local_20,1);
      _GetPosition__5ThingFP5RwV3d(param_1,&local_1c);
      _MoveTo__5ThingFfff((double)local_1c,
                          (double)(*(float *)(*(int *)(local_4c + -0x6fd8) + 0x18) + local_18),
                          (double)local_14,local_20);
      _BuildCollisionBox__5ThingFv(local_20);
      uVar2 = _GetController__5ThingFv(local_20);
      _SetTicks__15TrailControllerFs(uVar2,0);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(local_20,0x6a6);
      uVar3 = local_20;
    }
  }
  return uVar3;
}


// ==== .FloatUp__11TrailSpriteFP5Thing @ 10087b30 ====

undefined4 .debug::_FloatUp__11TrailSpriteFP5Thing(undefined8 param_1)

{
  undefined *puVar1;
  longlong lVar2;
  undefined8 uVar3;
  undefined4 uVar4;
  undefined4 local_30;
  float local_2c;
  float local_28;
  float local_24;
  
  puVar1 = PTR_DAT_100ab3f8;
  uVar4 = 0;
  if (DAT_100b8ac4 != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    lVar2 = FUN_100a3200();
    if (0 < lVar2) {
      _Get__14Collection_gdcFlPl(DAT_100b8ac4,lVar2 + -1,&local_30);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b8ac4,lVar2 + -1);
      _UseThing__5ThingFUc(local_30,1);
      _GetPosition__5ThingFP5RwV3d(param_1,&local_2c);
      _MoveTo__5ThingFfff((double)local_2c,(double)(*(float *)(puVar1 + 0x1c) + local_28),
                          (double)local_24,local_30);
      _ImpetusTo__5ThingFfffUc
                ((double)*(float *)(puVar1 + 8),(double)*(float *)puVar1,
                 (double)*(float *)(puVar1 + 0x20),local_30);
      _BuildCollisionBox__5ThingFv(local_30);
      uVar3 = _GetController__5ThingFv(local_30);
      _SetTicks__15TrailControllerFs(uVar3,0);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(local_30,0x6af);
      uVar4 = local_30;
    }
  }
  return uVar4;
}


// ==== .Spark__11TrailSpriteFP5Thing @ 10087c90 ====

void .debug::_Spark__11TrailSpriteFP5Thing(undefined8 param_1)

{
  _Spark__11TrailSpriteFP5Things(param_1,0x6a4);
  return;
}


// ==== .ThrowSpark__11TrailSpriteFP5Things @ 10087cf0 ====

undefined4 .debug::_ThrowSpark__11TrailSpriteFP5Things(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  int iVar2;
  longlong lVar3;
  short sVar6;
  uint uVar5;
  short sVar7;
  undefined8 uVar4;
  undefined4 uVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  int local_ac;
  undefined4 local_80;
  float local_7c;
  float local_78;
  float local_74;
  
  puVar1 = PTR_DAT_100ab3f8;
  uVar8 = 0;
  if (DAT_100b8ac4 != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    lVar3 = FUN_100a3200();
    if (0 < lVar3) {
      _Get__14Collection_gdcFlPl(DAT_100b8ac4,lVar3 + -1,&local_80);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b8ac4,lVar3 + -1);
      iVar2 = local_ac;
      _UseThing__5ThingFUc(local_80,1);
      sVar6 = _GetRandom(6);
      uVar5 = _GetRandom(6);
      sVar7 = _GetRandom(6);
      dVar11 = **(double **)(iVar2 + -0x6fdc);
      dVar9 = (double)(float)((double)CONCAT44(0x43300000,uVar5 & 0xffff) -
                             (*(double **)(iVar2 + -0x6fdc))[1]);
      dVar12 = (double)*(float *)puVar1;
      dVar10 = (double)(float)((double)CONCAT44(0x43300000,(int)sVar6 ^ 0x80000000) - dVar11);
      dVar14 = (double)(float)(dVar12 * dVar9 + (double)*(float *)(puVar1 + 4));
      dVar13 = (double)(float)(dVar12 * dVar10);
      dVar15 = (double)(float)(dVar12 * (double)(float)((double)CONCAT44(0x43300000,
                                                                         (int)sVar7 ^ 0x80000000) -
                                                       dVar11));
      _GetPosition__5ThingFP5RwV3d(dVar9,dVar10,dVar11,dVar12,param_1,&local_7c);
      _MoveTo__5ThingFfff((double)(float)((double)local_7c + dVar13),
                          (double)(float)((double)local_78 + dVar14),
                          (double)(float)((double)local_74 + dVar15),local_80);
      uVar4 = _GetController__5ThingFv(local_80);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar4,param_1);
      _SetTicks__15TrailControllerFs(uVar4,0x10);
      _SetFollowDistance__16FollowControllerFfff(dVar13,dVar14,dVar15,uVar4);
      _UseGravity__15TrailControllerFUc(uVar4,0);
      sVar6 = _GetRandom(0x29);
      sVar7 = _GetRandom(0x29);
      _ImpetusTo__5ThingFfffUc
                ((double)(*(float *)(puVar1 + 0x24) *
                         (float)((double)CONCAT44(0x43300000,
                                                  (int)(short)(sVar6 + -0x14) ^ 0x80000000) -
                                **(double **)(local_ac + -0x6fdc))),(double)*(float *)(puVar1 + 8),
                 (double)(*(float *)(puVar1 + 0x24) *
                         (float)((double)CONCAT44(0x43300000,
                                                  (int)(short)(sVar7 + -0x14) ^ 0x80000000) -
                                **(double **)(local_ac + -0x6fdc))),local_80);
      _BuildCollisionBox__5ThingFv(local_80);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(local_80,0x6a6);
      _SetTransferMode__10BackgroundFs(local_80,param_2);
      uVar8 = local_80;
    }
  }
  return uVar8;
}


// ==== .ThrowPart__11TrailSpriteFP5Things @ 10087fb0 ====

undefined4 .debug::_ThrowPart__11TrailSpriteFP5Things(undefined8 param_1,undefined8 param_2)

{
  float fVar1;
  undefined *puVar2;
  longlong lVar3;
  short sVar7;
  uint uVar5;
  short sVar8;
  undefined8 uVar4;
  int iVar6;
  undefined4 uVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  int local_ac;
  undefined4 local_80;
  float local_7c;
  float local_78;
  float local_74;
  
  puVar2 = PTR_DAT_100ab3f8;
  uVar9 = 0;
  if (DAT_100b8ac4 != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    lVar3 = FUN_100a3200();
    if (0 < lVar3) {
      _Get__14Collection_gdcFlPl(DAT_100b8ac4,lVar3 + -1,&local_80);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b8ac4,lVar3 + -1);
      iVar6 = local_ac;
      _UseThing__5ThingFUc(local_80,1);
      sVar7 = _GetRandom(6);
      uVar5 = _GetRandom(6);
      sVar8 = _GetRandom(6);
      dVar12 = **(double **)(iVar6 + -0x6fdc);
      dVar10 = (double)(float)((double)CONCAT44(0x43300000,uVar5 & 0xffff) -
                              (*(double **)(iVar6 + -0x6fdc))[1]);
      dVar13 = (double)*(float *)puVar2;
      dVar11 = (double)(float)((double)CONCAT44(0x43300000,(int)sVar7 ^ 0x80000000) - dVar12);
      dVar15 = (double)(float)(dVar13 * dVar10 + (double)*(float *)(puVar2 + 4));
      dVar14 = (double)(float)(dVar13 * dVar11);
      dVar16 = (double)(float)(dVar13 * (double)(float)((double)CONCAT44(0x43300000,
                                                                         (int)sVar8 ^ 0x80000000) -
                                                       dVar12));
      _GetPosition__5ThingFP5RwV3d(dVar10,dVar11,dVar12,dVar13,param_1,&local_7c);
      _MoveTo__5ThingFfff((double)(float)((double)local_7c + dVar14),
                          (double)(float)((double)local_78 + dVar15),
                          (double)(float)((double)local_74 + dVar16),local_80);
      uVar4 = _GetController__5ThingFv(local_80);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar4,param_1);
      sVar7 = _GetRandom(0x10);
      _SetTicks__15TrailControllerFs(uVar4,sVar7 + 4);
      _SetFollowDistance__16FollowControllerFfff(dVar14,dVar15,dVar16,uVar4);
      _UseGravity__15TrailControllerFUc(uVar4,1);
      sVar7 = _GetRandom(0x29);
      iVar6 = _GetRandom(0x15);
      sVar8 = _GetRandom(0x29);
      dVar10 = **(double **)(local_ac + -0x6fdc);
      fVar1 = *(float *)(puVar2 + 0x28);
      _ImpetusTo__5ThingFfffUc
                ((double)(fVar1 * (float)((double)CONCAT44(0x43300000,
                                                           (int)(short)(sVar7 + -0x14) ^ 0x80000000)
                                         - dVar10)),
                 (double)(fVar1 * (float)((double)CONCAT44(0x43300000,iVar6 + 0x1eU & 0xffff) -
                                         (*(double **)(local_ac + -0x6fdc))[1])),
                 (double)(fVar1 * (float)((double)CONCAT44(0x43300000,
                                                           (int)(short)(sVar8 + -0x14) ^ 0x80000000)
                                         - dVar10)),local_80);
      _BuildCollisionBox__5ThingFv(local_80);
      sVar7 = _GetRandom(6);
      FUN_100a3200(local_80,sVar7 + 0x6a7);
      _SetTransferMode__10BackgroundFs(local_80,param_2);
      uVar9 = local_80;
    }
  }
  return uVar9;
}


// ==== .ThrowSpark__11TrailSpriteFP5RwV3ds @ 100882c0 ====

undefined4 .debug::_ThrowSpark__11TrailSpriteFP5RwV3ds(float *param_1,undefined8 param_2)

{
  undefined *puVar1;
  longlong lVar2;
  undefined8 uVar3;
  undefined4 uVar4;
  double dVar5;
  undefined4 local_30 [12];
  
  puVar1 = PTR_DAT_100ab3f8;
  uVar4 = 0;
  if (DAT_100b8ac4 != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    lVar2 = FUN_100a3200();
    if (0 < lVar2) {
      _Get__14Collection_gdcFlPl(DAT_100b8ac4,lVar2 + -1,local_30);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b8ac4,lVar2 + -1);
      _UseThing__5ThingFUc(local_30[0],1);
      _MoveTo__5ThingFfff((double)*param_1,(double)param_1[1],(double)param_1[2],local_30[0]);
      uVar3 = _GetController__5ThingFv(local_30[0]);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar3,0);
      _SetTicks__15TrailControllerFs(uVar3,0x10);
      dVar5 = (double)*(float *)(puVar1 + 8);
      _SetFollowDistance__16FollowControllerFfff(dVar5,dVar5,dVar5,uVar3);
      _UseGravity__15TrailControllerFUc(uVar3,0);
      dVar5 = (double)*(float *)(puVar1 + 8);
      _ImpetusTo__5ThingFfffUc(dVar5,dVar5,dVar5,local_30[0]);
      _BuildCollisionBox__5ThingFv(local_30[0]);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(local_30[0],0x6b0);
      _SetTransferMode__10BackgroundFs(local_30[0],param_2);
      uVar4 = local_30[0];
    }
  }
  return uVar4;
}


// ==== .Spark__11TrailSpriteFP5Things @ 10088460 ====

undefined4 .debug::_Spark__11TrailSpriteFP5Things(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  longlong lVar2;
  short sVar5;
  uint uVar4;
  short sVar6;
  undefined8 uVar3;
  undefined4 uVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  int local_9c;
  undefined4 local_70;
  float local_6c;
  float local_68;
  float local_64;
  
  puVar1 = PTR_DAT_100ab3f8;
  uVar7 = 0;
  if (DAT_100b8ac4 != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    lVar2 = FUN_100a3200();
    if (0 < lVar2) {
      _Get__14Collection_gdcFlPl(DAT_100b8ac4,lVar2 + -1,&local_70);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b8ac4,lVar2 + -1);
      _UseThing__5ThingFUc(local_70,1);
      sVar5 = _GetRandom(6);
      uVar4 = _GetRandom(6);
      sVar6 = _GetRandom(6);
      dVar10 = **(double **)(local_9c + -0x6fdc);
      dVar8 = (double)(float)((double)CONCAT44(0x43300000,uVar4 & 0xffff) -
                             (*(double **)(local_9c + -0x6fdc))[1]);
      dVar11 = (double)*(float *)puVar1;
      dVar9 = (double)(float)((double)CONCAT44(0x43300000,(int)sVar5 ^ 0x80000000) - dVar10);
      dVar13 = (double)(float)(dVar11 * dVar8 + (double)*(float *)(puVar1 + 4));
      dVar12 = (double)(float)(dVar11 * dVar9);
      dVar14 = (double)(float)(dVar11 * (double)(float)((double)CONCAT44(0x43300000,
                                                                         (int)sVar6 ^ 0x80000000) -
                                                       dVar10));
      _GetPosition__5ThingFP5RwV3d(dVar8,dVar9,dVar10,dVar11,param_1,&local_6c);
      _MoveTo__5ThingFfff((double)(float)((double)local_6c + dVar12),
                          (double)(float)((double)local_68 + dVar13),
                          (double)(float)((double)local_64 + dVar14),local_70);
      dVar8 = (double)*(float *)(puVar1 + 8);
      _ImpetusTo__5ThingFfffUc(dVar8,dVar8,dVar8,local_70);
      uVar3 = _GetController__5ThingFv(local_70);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar3,param_1);
      _SetTicks__15TrailControllerFs(uVar3,0);
      _SetFollowDistance__16FollowControllerFfff(dVar12,dVar13,dVar14,uVar3);
      _UseGravity__15TrailControllerFUc(uVar3,0);
      _SetTransferMode__10BackgroundFs(local_70,0x24);
      _BuildCollisionBox__5ThingFv(local_70);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(local_70,param_2);
      uVar7 = local_70;
    }
  }
  return uVar7;
}
