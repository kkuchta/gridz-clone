// ==== .__ct__12BulletSpriteFv @ 1008e140 ====

undefined4 * .debug::___ct__12BulletSpriteFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  double dVar5;
  
  puVar3 = PTR_DAT_100ab428;
  ppuVar4 = &_toc;
  ___ct__10Sprite_gdcFv();
  dVar5 = (double)*(float *)(puVar3 + 8);
  *param_1 = ppuVar4 + 0xbc3;
  uVar1 = *(undefined4 *)puVar3;
  *(undefined2 *)(param_1 + 1) = 0xa5;
  uVar2 = *(undefined4 *)(puVar3 + 4);
  *(undefined2 *)(param_1 + 4) = 0x10;
  *(undefined1 *)((int)param_1 + 0x26) = 1;
  param_1[0x17] = uVar1;
  param_1[0x18] = uVar2;
  *(undefined2 *)((int)param_1 + 0x10a) = 0x11;
  *(undefined2 *)((int)param_1 + 0x13a) = 0;
  *(undefined2 *)(param_1 + 0x4f) = 0x10;
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x2b);
  dVar5 = (double)*(float *)(puVar3 + 0xc);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x2e);
  _BuildCollisionBox__5ThingFv(param_1);
  return param_1;
}


// ==== .__dt__12BulletSpriteFv @ 1008e230 ====

undefined4 * .debug::___dt__12BulletSpriteFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b52dc;
    ___dt__10Sprite_gdcFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .FireBullet__12BulletSpriteFP5Thingf @ 1008e2c0 ====

int .debug::_FireBullet__12BulletSpriteFP5Thingf(undefined8 param_1,int param_2)

{
  float fVar1;
  undefined *puVar2;
  longlong lVar3;
  undefined2 uVar4;
  int iVar5;
  int local_40 [16];
  
  puVar2 = PTR_DAT_100ab428;
  iVar5 = 0;
  if (DAT_100b8ae0 != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    lVar3 = FUN_100a3200();
    if (0 < lVar3) {
      _Get__14Collection_gdcFlPl(DAT_100b8ae0,lVar3 + -1,local_40);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b8ae0,lVar3 + -1);
      _UseThing__5ThingFUc(local_40[0],1);
      fVar1 = *(float *)(puVar2 + 0x10);
      *(undefined2 *)(local_40[0] + 0x14) = 10;
      *(undefined2 *)(local_40[0] + 0x114) = 0;
      *(undefined2 *)(local_40[0] + 0x132) = 0;
      *(undefined4 *)(local_40[0] + 100) = *(undefined4 *)(param_2 + 100);
      *(undefined4 *)(local_40[0] + 0x68) = *(undefined4 *)(param_2 + 0x68);
      *(undefined4 *)(local_40[0] + 0x6c) = *(undefined4 *)(param_2 + 0x6c);
      _MoveBy__5ThingFfffUc((double)fVar1,param_1,(double)fVar1,local_40[0]);
      *(undefined4 *)(local_40[0] + 0x44) = *(undefined4 *)(param_2 + 0x44);
      *(undefined4 *)(local_40[0] + 0x48) = *(undefined4 *)(param_2 + 0x48);
      *(undefined4 *)(local_40[0] + 0x4c) = *(undefined4 *)(param_2 + 0x4c);
      *(undefined4 *)(local_40[0] + 0x70) = *(undefined4 *)(param_2 + 0x70);
      *(undefined4 *)(local_40[0] + 0x74) = *(undefined4 *)(param_2 + 0x74);
      *(undefined4 *)(local_40[0] + 0x78) = *(undefined4 *)(param_2 + 0x78);
      *(undefined4 *)(local_40[0] + 0xfe) = *(undefined4 *)(param_2 + 0xfe);
      *(undefined4 *)(local_40[0] + 0x102) = *(undefined4 *)(param_2 + 0x102);
      *(undefined4 *)(local_40[0] + 0x106) = *(undefined4 *)(param_2 + 0x106);
      *(int *)(local_40[0] + 0x134) = param_2;
      uVar4 = _GetObjectID__9GDCObjectFv(param_2);
      *(undefined2 *)(local_40[0] + 0x138) = uVar4;
      *(undefined1 *)(local_40[0] + 0x26) = 1;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(local_40[0],0x44d);
      iVar5 = local_40[0];
    }
  }
  return iVar5;
}


// ==== .DrawDebugInfo__12BulletSpriteFP6Window @ 1008e470 ====

void .debug::_DrawDebugInfo__12BulletSpriteFP6Window(int param_1,undefined8 param_2)

{
  char cVar1;
  undefined4 local_12c;
  undefined1 auStack_110 [272];
  
  _DrawDebugString__6WindowFPc(param_2,s_Bullet_Info__100b5370);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 100) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b537d,s_X_Position_100b5389,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 100) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x68) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b537d,s_Y_Position_100b5394,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x68) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x6c) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b537d,s_Z_Position_100b539f,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x6c) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  cVar1 = _IsInScene__5ThingFv(param_1);
  if (cVar1 == '\0') {
    _DrawDebugString__6WindowFPc(param_2,s_Not_In_Scene_100b53b3);
  }
  else {
    _DrawDebugString__6WindowFPc(param_2,s_In_Scene_100b53aa);
  }
  if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(*(int *)(param_1 + 0xc),param_2);
  }
  return;
}


// ==== .PrivateUseThing__12BulletSpriteFUc @ 1008e5f0 ====

void .debug::_PrivateUseThing__12BulletSpriteFUc(int param_1,char param_2)

{
  if (param_2 == '\0') {
    if (*(short *)(param_1 + 0x10) != 0) {
      if (DAT_100b8ae0 == 0) {
        if (param_1 != 0) {
                    /* VCALL slot 0x8: __dt */
          FUN_100a3200(param_1,1);
        }
      }
      else {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200(DAT_100b8ae0,param_1);
        *(undefined2 *)(param_1 + 0x10) = 0;
        *(undefined2 *)(param_1 + 0x13c) = 0x10;
        *(undefined2 *)(param_1 + 0x13a) = 0;
        *(undefined1 *)(param_1 + 0x26) = 0;
        *(undefined1 *)(param_1 + 0x24) = 0;
      }
    }
  }
  else {
    *(undefined2 *)(param_1 + 0x10) = *(undefined2 *)(param_1 + 0x13c);
  }
  return;
}


// ==== .DisposeBullets__12BulletSpriteFv @ 1008e6e0 ====

void .debug::_DisposeBullets__12BulletSpriteFv(void)

{
  if (DAT_100b8ae0 != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(DAT_100b8ae0,PTR_PTR_100aa8e0,0);
    if (DAT_100b8ae0 != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(DAT_100b8ae0,1);
    }
    DAT_100b8ae0 = 0;
  }
  return;
}


// ==== .Init__12BulletSpriteFv @ 1008e790 ====

void .debug::_Init__12BulletSpriteFv(int param_1)

{
  ulonglong uVar1;
  
  *(undefined2 *)(param_1 + 0x12) = 0xffff;
  _Init__10BackgroundFv();
  if (DAT_100b8ae0 == 0) {
    uVar1 = FUN_1009c350(0x1c);
    if (uVar1 != 0) {
      ___ct__14Collection_gdcFv();
    }
    DAT_100b8ae0 = (int)uVar1;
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
  FUN_100a3200(DAT_100b8ae0,param_1);
  *(undefined2 *)(param_1 + 0x12) = 1;
  return;
}


// ==== .NilShooter__12BulletSpriteFv @ 1008e880 ====

void .debug::_NilShooter__12BulletSpriteFv(int param_1)

{
  *(undefined4 *)(param_1 + 0x134) = 0;
  return;
}


// ==== .InitMissile__12BulletSpriteFv @ 1008e8c0 ====

void .debug::_InitMissile__12BulletSpriteFv(int param_1)

{
  ulonglong uVar1;
  
  *(undefined2 *)(param_1 + 0x12) = 0xffff;
  _Init__10BackgroundFv();
  if (DAT_100b8adc == 0) {
    uVar1 = FUN_1009c350(0x1c);
    if (uVar1 != 0) {
      ___ct__14Collection_gdcFv();
    }
    DAT_100b8adc = (int)uVar1;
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
  FUN_100a3200(DAT_100b8adc,param_1);
  *(undefined2 *)(param_1 + 0x12) = 1;
  return;
}


// ==== .FireMissile__12BulletSpriteFP5ThingP5Thing @ 1008e9b0 ====

int .debug::_FireMissile__12BulletSpriteFP5ThingP5Thing(int param_1,undefined8 param_2)

{
  longlong lVar1;
  undefined2 uVar3;
  undefined8 uVar2;
  int iVar4;
  int local_30 [12];
  
  iVar4 = 0;
  if (DAT_100b8adc != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    lVar1 = FUN_100a3200();
    if (0 < lVar1) {
      _Get__14Collection_gdcFlPl(DAT_100b8adc,lVar1 + -1,local_30);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b8adc,lVar1 + -1);
      _UseThing__5ThingFUc(local_30[0],1);
      *(undefined2 *)(local_30[0] + 0x14) = 10;
      *(undefined2 *)(local_30[0] + 0x114) = 0;
      *(undefined2 *)(local_30[0] + 0x132) = 0;
      *(undefined4 *)(local_30[0] + 100) = *(undefined4 *)(param_1 + 100);
      *(undefined4 *)(local_30[0] + 0x68) = *(undefined4 *)(param_1 + 0x68);
      *(undefined4 *)(local_30[0] + 0x6c) = *(undefined4 *)(param_1 + 0x6c);
      *(undefined4 *)(local_30[0] + 0x70) = *(undefined4 *)(param_1 + 0x70);
      *(undefined4 *)(local_30[0] + 0x74) = *(undefined4 *)(param_1 + 0x74);
      *(undefined4 *)(local_30[0] + 0x78) = *(undefined4 *)(param_1 + 0x78);
      *(undefined4 *)(local_30[0] + 0xfe) = *(undefined4 *)(param_1 + 0xfe);
      *(undefined4 *)(local_30[0] + 0x102) = *(undefined4 *)(param_1 + 0x102);
      *(undefined4 *)(local_30[0] + 0x106) = *(undefined4 *)(param_1 + 0x106);
      *(undefined4 *)(local_30[0] + 0x44) = *(undefined4 *)(param_1 + 0x44);
      *(undefined4 *)(local_30[0] + 0x48) = *(undefined4 *)(param_1 + 0x48);
      *(undefined4 *)(local_30[0] + 0x4c) = *(undefined4 *)(param_1 + 0x4c);
      *(undefined1 *)(local_30[0] + 0x26) = 1;
      *(int *)(local_30[0] + 0x134) = param_1;
      uVar3 = _GetObjectID__9GDCObjectFv(param_1);
      *(undefined2 *)(local_30[0] + 0x138) = uVar3;
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(*(undefined4 *)(local_30[0] + 0xc),param_2);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(local_30[0],0x44d);
      lVar1 = _GetGroundBlip__10GroundBlipFv();
      iVar4 = local_30[0];
      if (lVar1 != 0) {
        _UseThing__5ThingFUc(lVar1,1);
        uVar2 = _GetController__5ThingFv(lVar1);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
        FUN_100a3200(uVar2,local_30[0]);
        _CheckState__10ControllerFs(uVar2,0x5e1);
      }
    }
  }
  return iVar4;
}


// ==== .GetShooter__12BulletSpriteFv @ 1008eba0 ====

undefined4 .debug::_GetShooter__12BulletSpriteFv(int param_1)

{
  char cVar1;
  
  cVar1 = _ValidateObjectID__FP9GDCObjects
                    (*(undefined4 *)(param_1 + 0x134),*(undefined2 *)(param_1 + 0x138));
  if (cVar1 == '\0') {
    *(undefined4 *)(param_1 + 0x134) = 0;
  }
  return *(undefined4 *)(param_1 + 0x134);
}


// ==== .GetShooterID__12BulletSpriteFv @ 1008ec20 ====

undefined2 .debug::_GetShooterID__12BulletSpriteFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x138);
}


// ==== .FirePartInDirection__12BulletSpriteFP5Thingff @ 1008ec60 ====

int .debug::_FirePartInDirection__12BulletSpriteFP5Thingff
              (undefined8 param_1,double param_2,int param_3)

{
  float fVar1;
  undefined *puVar2;
  longlong lVar3;
  undefined2 uVar4;
  int iVar5;
  int local_40 [16];
  
  puVar2 = PTR_DAT_100ab428;
  iVar5 = 0;
  if (DAT_100b8ae0 != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    lVar3 = FUN_100a3200();
    if (0 < lVar3) {
      _Get__14Collection_gdcFlPl(DAT_100b8ae0,lVar3 + -1,local_40);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b8ae0,lVar3 + -1);
      _UseThing__5ThingFUc(local_40[0],1);
      fVar1 = *(float *)(puVar2 + 0x10);
      *(undefined2 *)(local_40[0] + 0x14) = 10;
      *(undefined2 *)(local_40[0] + 0x114) = 0;
      *(undefined2 *)(local_40[0] + 0x132) = 0;
      *(undefined4 *)(local_40[0] + 100) = *(undefined4 *)(param_3 + 100);
      *(undefined4 *)(local_40[0] + 0x68) = *(undefined4 *)(param_3 + 0x68);
      *(undefined4 *)(local_40[0] + 0x6c) = *(undefined4 *)(param_3 + 0x6c);
      _MoveBy__5ThingFfffUc((double)fVar1,param_1,(double)fVar1,local_40[0]);
      *(undefined4 *)(local_40[0] + 0x44) = *(undefined4 *)(param_3 + 0x44);
      *(undefined4 *)(local_40[0] + 0x48) = *(undefined4 *)(param_3 + 0x48);
      *(undefined4 *)(local_40[0] + 0x4c) = *(undefined4 *)(param_3 + 0x4c);
      *(undefined4 *)(local_40[0] + 0x70) = *(undefined4 *)(param_3 + 0x70);
      *(undefined4 *)(local_40[0] + 0x74) = *(undefined4 *)(param_3 + 0x74);
      *(undefined4 *)(local_40[0] + 0x78) = *(undefined4 *)(param_3 + 0x78);
      *(float *)(local_40[0] + 0x74) = (float)param_2;
      *(undefined4 *)(local_40[0] + 0xfe) = *(undefined4 *)(param_3 + 0xfe);
      *(undefined4 *)(local_40[0] + 0x102) = *(undefined4 *)(param_3 + 0x102);
      *(undefined4 *)(local_40[0] + 0x106) = *(undefined4 *)(param_3 + 0x106);
      *(int *)(local_40[0] + 0x134) = param_3;
      uVar4 = _GetObjectID__9GDCObjectFv(param_3);
      *(undefined2 *)(local_40[0] + 0x138) = uVar4;
      *(undefined1 *)(local_40[0] + 0x26) = 1;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(local_40[0],0x455);
      iVar5 = local_40[0];
    }
  }
  return iVar5;
}


// ==== .FireObject__12BulletSpriteFP5Thingfffs @ 1008ee20 ====

int .debug::_FireObject__12BulletSpriteFP5Thingfffs
              (undefined8 param_1,undefined8 param_2,undefined8 param_3,int param_4)

{
  longlong lVar1;
  undefined2 uVar2;
  undefined8 in_r7;
  int iVar3;
  int local_50 [20];
  
  iVar3 = 0;
  if (DAT_100b8ae0 != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    lVar1 = FUN_100a3200();
    if (0 < lVar1) {
      _Get__14Collection_gdcFlPl(DAT_100b8ae0,lVar1 + -1,local_50);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b8ae0,lVar1 + -1);
      _UseThing__5ThingFUc(local_50[0],1);
      *(undefined2 *)(local_50[0] + 0x14) = 10;
      *(undefined2 *)(local_50[0] + 0x114) = 0;
      *(undefined2 *)(local_50[0] + 0x132) = 0;
      *(undefined4 *)(local_50[0] + 100) = *(undefined4 *)(param_4 + 100);
      *(undefined4 *)(local_50[0] + 0x68) = *(undefined4 *)(param_4 + 0x68);
      *(undefined4 *)(local_50[0] + 0x6c) = *(undefined4 *)(param_4 + 0x6c);
      *(undefined4 *)(local_50[0] + 0x44) = *(undefined4 *)(param_4 + 0x44);
      *(undefined4 *)(local_50[0] + 0x48) = *(undefined4 *)(param_4 + 0x48);
      *(undefined4 *)(local_50[0] + 0x4c) = *(undefined4 *)(param_4 + 0x4c);
      *(undefined4 *)(local_50[0] + 0x70) = *(undefined4 *)(param_4 + 0x70);
      *(undefined4 *)(local_50[0] + 0x74) = *(undefined4 *)(param_4 + 0x74);
      *(undefined4 *)(local_50[0] + 0x78) = *(undefined4 *)(param_4 + 0x78);
      *(undefined4 *)(local_50[0] + 0xfe) = *(undefined4 *)(param_4 + 0xfe);
      *(undefined4 *)(local_50[0] + 0x102) = *(undefined4 *)(param_4 + 0x102);
      *(undefined4 *)(local_50[0] + 0x106) = *(undefined4 *)(param_4 + 0x106);
      _MoveBy__5ThingFfffUc(param_1,param_2,param_3,local_50[0]);
      *(int *)(local_50[0] + 0x134) = param_4;
      uVar2 = _GetObjectID__9GDCObjectFv(param_4);
      *(undefined2 *)(local_50[0] + 0x138) = uVar2;
      *(undefined1 *)(local_50[0] + 0x26) = 1;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(local_50[0],in_r7);
      iVar3 = local_50[0];
    }
  }
  return iVar3;
}
