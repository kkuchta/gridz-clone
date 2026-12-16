// ==== .__ct__12SpriteCameraFv @ 10002f60 ====

int * .debug::___ct__12SpriteCameraFv(int *param_1)

{
  float fVar1;
  float *pfVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__6CameraFv();
  pfVar2 = (float *)ppuVar3[-0x1cd9];
  *param_1 = (int)(ppuVar3 + -0xebf);
  fVar1 = *pfVar2;
  *(undefined2 *)(param_1 + 1) = 0xb8;
  *(undefined1 *)((int)param_1 + 0x25) = 1;
  *(undefined2 *)(param_1 + 4) = 0xf;
  _SetCameraDistance__6CameraFf((double)fVar1,param_1);
  *(undefined1 *)((int)param_1 + 0x10b) = 0;
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
  FUN_100a3200(param_1);
  return param_1;
}


// ==== .__dt__12SpriteCameraFv @ 10003010 ====

undefined4 * .debug::___dt__12SpriteCameraFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100ae8d4;
    ___dt__6CameraFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PickClump__12SpriteCameraF5Point @ 100030a0 ====

undefined8 .debug::_PickClump__12SpriteCameraF5Point(void)

{
  return 0;
}


// ==== .Render__12SpriteCameraFUc @ 100030e0 ====

void .debug::_Render__12SpriteCameraFUc(int param_1,char param_2)

{
  if (*(int *)(param_1 + 0xfa) != 0) {
                    /* VCALL slot 0xa0: SetTexture | TestBullets | Use */
    FUN_100a3200();
    if (param_2 != '\0') {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      FUN_100a3200();
    }
    if (*(int *)(param_1 + 0xf6) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200(*(int *)(param_1 + 0xf6),param_1);
    }
    if (*(char *)(param_1 + 0x10b) != '\0') {
      _FadeGammaIn();
      *(undefined1 *)(param_1 + 0x10b) = 0;
    }
  }
  return;
}


// ==== .Reset__12SpriteCameraFv @ 100031c0 ====

void .debug::_Reset__12SpriteCameraFv(void)

{
  return;
}


// ==== .DrawDebugInfo__12SpriteCameraFP6Window @ 100031f0 ====

void .debug::_DrawDebugInfo__12SpriteCameraFP6Window(int param_1,undefined8 param_2)

{
  undefined4 local_12c;
  undefined1 auStack_110 [272];
  
  _DrawDebugString__6WindowFPc(param_2,s_Camera_Info__100ae960);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0xc4) >> 0x20);
  FUN_100a05e0(auStack_110,0x100ae96d,0x100ae979,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0xc4) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0xd0) >> 0x20);
  FUN_100a05e0(auStack_110,0x100ae96d,s_X_Right_100ae980,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0xd0) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 100) >> 0x20);
  FUN_100a05e0(auStack_110,0x100ae96d,s_X_Position_100ae988,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 100) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x68) >> 0x20);
  FUN_100a05e0(auStack_110,0x100ae96d,s_Y_Position_100ae993,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x68) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x6c) >> 0x20);
  FUN_100a05e0(auStack_110,0x100ae96d,s_Z_Position_100ae99e,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x6c) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x70) >> 0x20);
  FUN_100a05e0(auStack_110,0x100ae96d,s_X_Rotation_100ae9a9,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x70) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x74) >> 0x20);
  FUN_100a05e0(auStack_110,0x100ae96d,s_Y_Rotation_100ae9b4,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x74) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x78) >> 0x20);
  FUN_100a05e0(auStack_110,0x100ae96d,s_Z_Rotation_100ae9bf,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x78) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(*(int *)(param_1 + 0xc),param_2);
  }
  return;
}


// ==== .PrivateBuildCurrentViewMatrix__12SpriteCameraFv @ 10003440 ====

void .debug::_PrivateBuildCurrentViewMatrix__12SpriteCameraFv(int param_1)

{
  undefined *puVar1;
  double dVar2;
  
  puVar1 = PTR_DAT_100ab06c;
  dVar2 = (double)*(float *)(param_1 + 0x74);
  _BuildRotationMatrix__5ThingFP10RwMatrix4dfff
            ((double)*(float *)(PTR_DAT_100ab06c + 4),-dVar2,
             (double)*(float *)(PTR_DAT_100ab06c + 4),param_1,*(undefined4 *)(param_1 + 0xfe));
  *(undefined4 *)(param_1 + 0x7c) = *(undefined4 *)(param_1 + 100);
  *(undefined4 *)(param_1 + 0x80) = *(undefined4 *)(param_1 + 0x68);
  *(undefined4 *)(param_1 + 0x84) = *(undefined4 *)(param_1 + 0x6c);
  _RwTransformPoint__FP5RwV3dP10RwMatrix4d(param_1 + 0x7c,*(undefined4 *)(param_1 + 0xfe));
  _BuildRotationMatrix__5ThingFP10RwMatrix4dfff
            ((double)*(float *)(puVar1 + 4),dVar2,(double)*(float *)(puVar1 + 4),param_1,
             *(undefined4 *)(param_1 + 0x102));
  return;
}
