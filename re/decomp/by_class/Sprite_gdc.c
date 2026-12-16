// ==== .__ct__10Sprite_gdcFv @ 10084e00 ====

undefined4 * .debug::___ct__10Sprite_gdcFv(undefined4 *param_1)

{
  float fVar1;
  undefined4 uVar2;
  float fVar3;
  undefined *puVar4;
  undefined **ppuVar5;
  
  puVar4 = PTR_DAT_100ab3d8;
  ppuVar5 = &_toc;
  ___ct__10BackgroundFv();
  fVar1 = *(float *)(puVar4 + 4);
  *param_1 = ppuVar5 + 0x9d0;
  uVar2 = *(undefined4 *)puVar4;
  *(undefined2 *)(param_1 + 1) = 0x9c;
  *(undefined2 *)((int)param_1 + 0xf6) = 0x24;
  fVar3 = *(float *)(puVar4 + 8);
  *(undefined2 *)(param_1 + 4) = 0x11;
  *(undefined1 *)((int)param_1 + 0x27) = 0;
  *(undefined2 *)(param_1 + 0x4c) = 0;
  *(undefined2 *)((int)param_1 + 0x10a) = 0x21;
  param_1[0x37] = uVar2;
  _SetVector((double)fVar1,(double)fVar3,(double)fVar1,param_1 + 0x2b);
  _SetVector((double)*(float *)(puVar4 + 0xc),(double)*(float *)(puVar4 + 0x10),
             (double)*(float *)(puVar4 + 0xc),param_1 + 0x2e);
  _BuildCollisionBox__5ThingFv(param_1);
  *(undefined2 *)((int)param_1 + 0x132) = 0;
  return param_1;
}


// ==== .__dt__10Sprite_gdcFv @ 10084ef0 ====

undefined4 * .debug::___dt__10Sprite_gdcFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = s_Cannot_Build_Clipping_Offsets_100b4af3 + 0x1d;
    ___dt__10BackgroundFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .AddToScene__10Sprite_gdcFP6Camera @ 10084f80 ====

void .debug::_AddToScene__10Sprite_gdcFP6Camera(int param_1,undefined8 param_2)

{
  double dVar1;
  undefined **ppuVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  double dVar5;
  int local_6c;
  undefined1 local_40 [2];
  short sStack_3e;
  undefined1 local_3c [2];
  undefined1 local_3a [58];
  
  ppuVar2 = &_toc;
  if (*(int *)(param_1 + 0xf2) != 0) {
    dVar5 = (double)_GetScale__6CameraFf((double)*(float *)(param_1 + 0x84),param_2);
    if ((double)*(float *)(ppuVar2[-0x1bfe] + 0x14) < dVar5) {
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
      uVar3 = FUN_100a3200(param_2);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(uVar3,local_40);
      dVar1 = (double)(*(float *)(param_1 + 0x7c) * *(float *)(local_6c + 0x5394)) / dVar5;
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
      uVar4 = FUN_100a3200(uVar3,*(undefined2 *)(param_1 + 0xfc));
      *(int *)(param_1 + 0xf8) = (int)uVar4;
      if ((uVar4 & 0xffffffff) != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
        FUN_100a3200(uVar4,local_3a,local_3c);
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
        FUN_100a3200(dVar5,*(undefined4 *)(param_1 + 0xf2),*(undefined4 *)(param_1 + 0xf8),
                     *(undefined2 *)(param_1 + 0xf6),sStack_3e + (short)(int)dVar1,
                     *(undefined2 *)(param_1 + 0x132),*(undefined1 *)(param_1 + 0x116),
                     *(undefined1 *)(param_1 + 0x117),*(undefined2 *)(param_1 + 0x10a));
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
        FUN_100a3200(*(undefined4 *)(local_6c + 0x5350),param_1,param_1 + 0x10c);
      }
    }
  }
  return;
}


// ==== .Project__10Sprite_gdcFP6Camera @ 10085160 ====

void .debug::_Project__10Sprite_gdcFP6Camera(int param_1,longlong param_2)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  double dVar4;
  undefined8 uVar5;
  float local_30;
  float local_2c;
  float local_28;
  undefined4 local_24;
  float local_20;
  
  puVar3 = PTR_DAT_100ab3d8;
  if (param_2 != 0) {
    if (DAT_100b7658 == '\0') {
      _GetRotationParts__6CameraFPfPf(param_2,&local_30,&local_2c);
      _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(param_1 + 100,param_2 + 100,&local_28);
      fVar1 = *(float *)(puVar3 + 0x14);
      *(float *)(param_1 + 0x7c) = local_28 * local_2c + local_20 * -local_30;
      *(undefined4 *)(param_1 + 0x80) = local_24;
      *(float *)(param_1 + 0x84) = local_28 * local_30 + local_20 * local_2c;
      *(float *)(param_1 + 0x102) = fVar1;
      if (fVar1 != local_20) {
        dVar4 = .glue::atan((double)(local_28 / local_20));
        fVar1 = *(float *)(puVar3 + 0x14);
        fVar2 = (float)dVar4 * *(float *)(puVar3 + 0x18) * *(float *)(puVar3 + 0x1c);
        *(float *)(param_1 + 0x102) = fVar2;
        dVar4 = (double)_AddAngle((double)fVar2,(double)fVar1);
        *(float *)(param_1 + 0x102) = (float)dVar4;
        if (*(float *)(puVar3 + 0x14) < local_20) {
          dVar4 = (double)_AddAngle((double)*(float *)(param_1 + 0x102),
                                    (double)*(float *)(puVar3 + 0x20));
          *(float *)(param_1 + 0x102) = (float)dVar4;
        }
      }
      uVar5 = _AddAngle((double)*(float *)(param_1 + 0x74),(double)*(float *)(puVar3 + 0x20));
      _AddAngle(uVar5,-(double)*(float *)(param_1 + 0x102));
      *(undefined2 *)(param_1 + 0x132) = *(undefined2 *)(param_1 + 0x114);
      if (*(int *)(param_1 + 0xf2) != 0) {
        _ChangeFrame__9AnimWorldFPsfsPUcPUc(*(int *)(param_1 + 0xf2),param_1 + 0x132);
      }
    }
    else {
      dVar4 = (double)_AngleToTarget__5ThingFP5Thing();
      *(float *)(param_1 + 0x102) = (float)dVar4;
      _AddAngle((double)*(float *)(param_1 + 0x74),-(double)(float)dVar4);
      *(undefined2 *)(param_1 + 0x132) = *(undefined2 *)(param_1 + 0x114);
      if (*(int *)(param_1 + 0xf2) != 0) {
        _ChangeFrame__9AnimWorldFPsfsPUcPUc(*(int *)(param_1 + 0xf2),param_1 + 0x132);
      }
    }
  }
  return;
}


// ==== .ResetLimits__10Sprite_gdcFv @ 10085360 ====

void .debug::_ResetLimits__10Sprite_gdcFv(longlong param_1)

{
  undefined *puVar1;
  double dVar2;
  
  puVar1 = PTR_DAT_100ab3d8;
  dVar2 = (double)*(float *)(PTR_DAT_100ab3d8 + 0x24);
  _SetVector(dVar2,dVar2,dVar2,param_1 + 0x118);
  dVar2 = (double)*(float *)(puVar1 + 0x28);
  _SetVector(dVar2,dVar2,dVar2,param_1 + 0x124);
  return;
}


// ==== .GetLimits__10Sprite_gdcFP5RwV3dP5RwV3d @ 10085400 ====

void .debug::_GetLimits__10Sprite_gdcFP5RwV3dP5RwV3d
               (int param_1,undefined4 *param_2,undefined4 *param_3)

{
  *param_2 = *(undefined4 *)(param_1 + 0x118);
  param_2[1] = *(undefined4 *)(param_1 + 0x11c);
  param_2[2] = *(undefined4 *)(param_1 + 0x120);
  *param_3 = *(undefined4 *)(param_1 + 0x124);
  param_3[1] = *(undefined4 *)(param_1 + 0x128);
  param_3[2] = *(undefined4 *)(param_1 + 300);
  return;
}


// ==== .DrawDebugInfo__10Sprite_gdcFP6Window @ 10085470 ====

void .debug::_DrawDebugInfo__10Sprite_gdcFP6Window(int param_1,undefined8 param_2)

{
  undefined4 local_12c;
  undefined1 auStack_110 [272];
  
  _DrawDebugString__6WindowFPc(param_2,s_Sprite_Info__100b4b94);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 100) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b4ba1,s_X_Position_100b4bad,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 100) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x68) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b4ba1,s_Y_Position_100b4bb8,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x68) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x6c) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b4ba1,s_Z_Position_100b4bc3,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x6c) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x70) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b4ba1,s_X_Rotation_100b4bce,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x70) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x74) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b4ba1,s_Y_Rotation_100b4bd9,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x74) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x78) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b4ba1,s_Z_Rotation_100b4be4,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x78) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x102) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b4ba1,s_Y_Camera_Angle_100b4bef,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x102) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  if (*(char *)(param_1 + 0x26) == '\0') {
    FUN_100a05e0(auStack_110,s_Not_In_Scene_100b4c07);
  }
  else {
    FUN_100a05e0(auStack_110,s_In_Scene_100b4bfe);
  }
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  if (*(char *)(param_1 + 0x29) == '\0') {
    FUN_100a05e0(auStack_110,s_Not_Visible_100b4c1c);
  }
  else {
    FUN_100a05e0(auStack_110,s_Visible_100b4c14);
  }
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(*(int *)(param_1 + 0xc),param_2);
  }
  return;
}


// ==== .ChangeFrame__10Sprite_gdcFUl @ 10085710 ====

undefined2 .debug::_ChangeFrame__10Sprite_gdcFUl(int param_1)

{
  undefined8 uVar1;
  
  uVar1 = _AddAngle((double)*(float *)(param_1 + 0x74),(double)*(float *)(PTR_DAT_100ab3d8 + 0x20));
  _AddAngle(uVar1,-(double)*(float *)(param_1 + 0x102));
  _ChangeFrame__9AnimWorldFPsfsPUcPUcUl(*(undefined4 *)(param_1 + 0xf2),param_1 + 0x114);
  *(undefined2 *)(param_1 + 0x132) = *(undefined2 *)(param_1 + 0x114);
  return *(undefined2 *)(param_1 + 0x114);
}


// ==== .BuildAnimationSequence__10Sprite_gdcFs @ 100857d0 ====

void .debug::_BuildAnimationSequence__10Sprite_gdcFs(void)

{
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
  FUN_100a3200();
  return;
}


// ==== .SetFrame__10Sprite_gdcFss @ 10085840 ====

undefined2 .debug::_SetFrame__10Sprite_gdcFss(int param_1,undefined2 param_2,short param_3)

{
  *(undefined2 *)(param_1 + 0x114) = param_2;
  if (param_3 != -1) {
    *(short *)(param_1 + 0xf6) = param_3;
  }
  return *(undefined2 *)(param_1 + 0x114);
}


// ==== .MakeObject__10Sprite_gdcFP9WorldItem @ 10085890 ====

longlong .debug::_MakeObject__10Sprite_gdcFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x134);
  if (lVar1 != 0) {
    ___ct__10Sprite_gdcFv();
  }
  return lVar1;
}


// ==== .AddToSceneAGL__10Sprite_gdcFP6Camera @ 10085910 ====

void .debug::_AddToSceneAGL__10Sprite_gdcFP6Camera(void)

{
  return;
}


// ==== .SetAnimation__10Sprite_gdcFP9AnimWorld @ 10085950 ====

void .debug::_SetAnimation__10Sprite_gdcFP9AnimWorld(void)

{
  _SetAnimation__10BackgroundFP9AnimWorld();
  return;
}


// ==== .SetAnimation__10Sprite_gdcFPc @ 100859b0 ====

void .debug::_SetAnimation__10Sprite_gdcFPc(void)

{
  _SetAnimation__10BackgroundFPc();
  return;
}


// ==== .Init__10Sprite_gdcFv @ 10085a10 ====

void .debug::_Init__10Sprite_gdcFv(undefined8 param_1)

{
  _Init__10BackgroundFv();
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
  FUN_100a3200(param_1);
  return;
}


// ==== .DrawAGLTexture__10Sprite_gdcFP6Camera @ 10085a80 ====

void .debug::_DrawAGLTexture__10Sprite_gdcFP6Camera(void)

{
  return;
}
