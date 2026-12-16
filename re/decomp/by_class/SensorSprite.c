// ==== .__ct__12SensorSpriteFv @ 1008f370 ====

undefined4 * .debug::___ct__12SensorSpriteFv(undefined4 *param_1)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  double dVar5;
  
  puVar3 = PTR_DAT_100ab42c;
  ppuVar4 = &_toc;
  ___ct__10Sprite_gdcFv();
  fVar1 = *(float *)puVar3;
  *param_1 = ppuVar4 + 0xc10;
  fVar2 = *(float *)(puVar3 + 4);
  *(undefined2 *)(param_1 + 1) = 0xad;
  *(undefined1 *)(param_1 + 10) = 1;
  _SetVector((double)fVar1,(double)fVar2,(double)fVar1,param_1 + 0x2b);
  _SetVector((double)*(float *)(puVar3 + 8),(double)*(float *)(puVar3 + 0xc),
             (double)*(float *)(puVar3 + 8),param_1 + 0x2e);
  dVar5 = (double)*(float *)(puVar3 + 0x10);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x28);
  _BuildCollisionBox__5ThingFv(param_1);
  _SetType__5ThingFs(param_1,0x16);
  return param_1;
}


// ==== .__dt__12SensorSpriteFv @ 1008f460 ====

undefined4 * .debug::___dt__12SensorSpriteFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5410;
    ___dt__10Sprite_gdcFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .Sensor_Sprite__12SensorSpriteFP5ThingP5Thing @ 1008f4f0 ====

undefined8
.debug::_Sensor_Sprite__12SensorSpriteFP5ThingP5Thing(undefined8 param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  lVar1 = _GetController__5ThingFv();
  if (lVar1 != 0) {
    _CheckTarget__16FollowControllerFv();
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
    uVar2 = FUN_100a3200(lVar1);
    if ((((uVar2 & 0xffffffff) != 0) && ((uVar2 & 0xffffffff) != (param_2 & 0xffffffff))) &&
       (uVar2 = _GetController__5ThingFv(), (uVar2 & 0xffffffff) != 0)) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
      FUN_100a3200(uVar2,param_2);
    }
  }
  return 0;
}


// ==== .Init__12SensorSpriteFv @ 1008f5d0 ====

void .debug::_Init__12SensorSpriteFv(int param_1)

{
  ulonglong uVar1;
  
  *(undefined2 *)(param_1 + 0x12) = 0xffff;
  _Init__10BackgroundFv();
  if (DAT_100b8ae8 == 0) {
    uVar1 = FUN_1009c350(0x1c);
    if (uVar1 != 0) {
      ___ct__14Collection_gdcFv();
    }
    DAT_100b8ae8 = (int)uVar1;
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
  FUN_100a3200(DAT_100b8ae8,param_1);
  *(undefined2 *)(param_1 + 0x12) = 1;
  return;
}


// ==== .PrivateUseThing__12SensorSpriteFUc @ 1008f6c0 ====

void .debug::_PrivateUseThing__12SensorSpriteFUc(int param_1,char param_2)

{
  if (param_2 == '\0') {
    if (*(short *)(param_1 + 0x10) == 0x16) {
      if (DAT_100b8ae8 == 0) {
        if (param_1 != 0) {
                    /* VCALL slot 0x8: __dt */
          FUN_100a3200(param_1,1);
        }
      }
      else {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200(DAT_100b8ae8,param_1);
        *(undefined2 *)(param_1 + 0x10) = 0;
      }
    }
  }
  else {
    *(undefined2 *)(param_1 + 0x10) = 0x16;
  }
  return;
}


// ==== .DisposeSensors__12SensorSpriteFv @ 1008f790 ====

void .debug::_DisposeSensors__12SensorSpriteFv(void)

{
  if (DAT_100b8ae8 != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(DAT_100b8ae8,PTR_PTR_100aa8e0,0);
    if (DAT_100b8ae8 != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(DAT_100b8ae8,1);
    }
    DAT_100b8ae8 = 0;
  }
  return;
}
