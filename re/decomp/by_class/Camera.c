// ==== .__ct__6CameraFv @ 10003520 ====

int * .debug::___ct__6CameraFv(int *param_1)

{
  int iVar1;
  float fVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  
  puVar3 = PTR_DAT_100ab070;
  ppuVar4 = &_toc;
  ___ct__5ThingFv();
  iVar1 = *(int *)puVar3;
  *param_1 = (int)(ppuVar4 + -0xe81);
  fVar2 = *(float *)(puVar3 + 4);
  *(undefined2 *)(param_1 + 1) = 0xb7;
  *(undefined4 *)((int)param_1 + 0xf2) = 0;
  *(undefined4 *)((int)param_1 + 0xf6) = 0;
  *(undefined4 *)((int)param_1 + 0xfa) = 0;
  *(undefined4 *)((int)param_1 + 0xfe) = 0;
  *(undefined4 *)((int)param_1 + 0x102) = 0;
  *(undefined4 *)((int)param_1 + 0x106) = 0;
  *(undefined1 *)((int)param_1 + 0x10a) = 1;
  param_1[0x45] = iVar1;
  param_1[0x46] = iVar1;
  param_1[0x47] = iVar1;
  param_1[0x48] = iVar1;
  param_1[0x49] = iVar1;
  *(undefined2 *)((int)param_1 + 0x12) = 1;
  _SetCameraDistance__6CameraFf((double)fVar2,param_1);
  return param_1;
}


// ==== .__dt__6CameraFv @ 100035f0 ====

undefined4 * .debug::___dt__6CameraFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100ae9cc;
    if (*(int *)((int)param_1 + 0xfe) != 0) {
      _RwDestroyMatrix__FP10RwMatrix4d();
      *(undefined4 *)((int)param_1 + 0xfe) = 0;
    }
    if (*(int *)((int)param_1 + 0x102) != 0) {
      _RwDestroyMatrix__FP10RwMatrix4d();
      *(undefined4 *)((int)param_1 + 0x102) = 0;
    }
    if (*(int *)((int)param_1 + 0x106) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)((int)param_1 + 0x106),1);
      *(undefined4 *)((int)param_1 + 0x106) = 0;
    }
    ___dt__5ThingFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .Init__6CameraFv @ 100036e0 ====

void .debug::_Init__6CameraFv(int param_1)

{
  ulonglong uVar1;
  int local_3c;
  
  _Init__5ThingFv();
  uVar1 = FUN_1009c350(0x28);
  if (uVar1 != 0) {
    ___ct__17OrderedCollectionFv();
  }
  *(int *)(param_1 + 0x106) = (int)uVar1;
  if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(uVar1,0x800);
    _SetSortFunction__17OrderedCollectionFPFll_l
              (*(undefined4 *)(param_1 + 0x106),*(undefined4 *)(local_3c + -0x7ab0));
  }
  return;
}


// ==== .SetScene__6CameraFP5Scene @ 10003790 ====

void .debug::_SetScene__6CameraFP5Scene(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0xf6) = param_2;
  return;
}


// ==== .UseWindow__6CameraFP6Window @ 100037d0 ====

void .debug::_UseWindow__6CameraFP6Window(int param_1,ulonglong param_2)

{
  if ((param_2 & 0xffffffff) != 0) {
    *(int *)(param_1 + 0xfa) = (int)param_2;
    _SetCamera__6WindowFP6Camera(param_2,param_1);
  }
  return;
}


// ==== .Render__6CameraFUc @ 10003840 ====

void .debug::_Render__6CameraFUc(void)

{
  return;
}


// ==== .Reset__6CameraFv @ 10003870 ====

void .debug::_Reset__6CameraFv(void)

{
  return;
}


// ==== .SetViewPort__6CameraFP4Rect @ 100038a0 ====

void .debug::_SetViewPort__6CameraFP4Rect(void)

{
  return;
}


// ==== .GetRelativePoint__6CameraFP5RwV3d @ 100038e0 ====

void .debug::_GetRelativePoint__6CameraFP5RwV3d(void)

{
  return;
}


// ==== .IsCamera__6CameraFv @ 10003920 ====

undefined8 .debug::_IsCamera__6CameraFv(void)

{
  return 1;
}


// ==== .GetScene__6CameraFv @ 10003950 ====

undefined4 .debug::_GetScene__6CameraFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0xf6);
}


// ==== .PickClump__6CameraF5Point @ 10003980 ====

undefined8 .debug::_PickClump__6CameraF5Point(int param_1,undefined4 param_2)

{
  undefined8 uVar1;
  undefined4 uStack0000001c;
  
  if (*(int *)(param_1 + 0xf6) == 0) {
    uVar1 = 0;
  }
  else {
    uStack0000001c = param_2;
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
    uVar1 = FUN_100a3200(*(int *)(param_1 + 0xf6),param_2,*(undefined4 *)(param_1 + 0xf2));
  }
  return uVar1;
}


// ==== .AddToScene__6CameraFPv @ 10003a00 ====

void .debug::_AddToScene__6CameraFPv(void)

{
  return;
}


// ==== .AddToScene__6CameraFP6Camera @ 10003a30 ====

void .debug::_AddToScene__6CameraFP6Camera(void)

{
  return;
}


// ==== .BuildCurrentViewMatrix__6CameraFv @ 10003a70 ====

void .debug::_BuildCurrentViewMatrix__6CameraFv(int param_1)

{
  undefined4 uVar1;
  double dVar2;
  double dVar3;
  
  if (*(int *)(param_1 + 0xfe) == 0) {
    uVar1 = _RwCreateMatrix__Fv();
    *(undefined4 *)(param_1 + 0xfe) = uVar1;
  }
  if (*(int *)(param_1 + 0x102) == 0) {
    uVar1 = _RwCreateMatrix__Fv();
    *(undefined4 *)(param_1 + 0x102) = uVar1;
  }
  dVar3 = (double)*(float *)(param_1 + 0x74);
  dVar2 = (double)_FastSinDegrees(dVar3);
  *(float *)(param_1 + 0x114) = (float)dVar2;
  dVar2 = (double)_FastCosDegrees(dVar3);
  dVar3 = -dVar3;
  *(float *)(param_1 + 0x118) = (float)dVar2;
  dVar2 = (double)_FastSinDegrees(dVar3);
  *(float *)(param_1 + 0x11c) = (float)dVar2;
  dVar2 = (double)_FastCosDegrees(dVar3);
  *(float *)(param_1 + 0x120) = (float)dVar2;
  if ((*(int *)(param_1 + 0xfe) != 0) && (*(int *)(param_1 + 0x102) != 0)) {
                    /* VCALL slot 0x84: DrawInsideLayer | FindClearDirection | FindSurfaceHeight |
                       HandleISpEvent | LoadArtPieces | NilShooter | PrivateBuildCurrentViewMatrix |
                       SaveFontInfo | SetOwner | zSetPointValue */
    FUN_100a3200(param_1);
  }
  return;
}


// ==== .SetCollisionBox__6CameraFv @ 10003b80 ====

void .debug::_SetCollisionBox__6CameraFv(longlong param_1)

{
  undefined *puVar1;
  
  puVar1 = PTR_DAT_100ab070;
  _SetVector((double)*(float *)PTR_DAT_100ab070,(double)*(float *)PTR_DAT_100ab070,
             (double)*(float *)(PTR_DAT_100ab070 + 8),param_1 + 0xa0);
  _SetVector((double)*(float *)(puVar1 + 0xc),(double)*(float *)(puVar1 + 8),
             (double)*(float *)(puVar1 + 0xc),param_1 + 0xac);
  _SetVector((double)*(float *)(puVar1 + 0x10),(double)*(float *)(puVar1 + 0x14),
             (double)*(float *)(puVar1 + 0x10),param_1 + 0xb8);
  _BuildCollisionBox__5ThingFv(param_1);
  return;
}


// ==== .SetCameraDistance__6CameraFf @ 10003c40 ====

void .debug::_SetCameraDistance__6CameraFf(undefined8 param_1)

{
  _SetCameraDistance();
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
  FUN_100a3200(param_1);
  return;
}


// ==== .GetScale__6CameraFf @ 10003cc0 ====

double .debug::_GetScale__6CameraFf(double param_1)

{
  if (param_1 <= (double)*(float *)(PTR_DAT_100ab070 + 4)) {
    return (double)((float)(param_1 * (double)DAT_100b775c) / DAT_100b7758);
  }
  return (double)*(float *)PTR_DAT_100ab070;
}


// ==== .PrivateBuildCurrentViewMatrix__6CameraFv @ 10003d20 ====

void .debug::_PrivateBuildCurrentViewMatrix__6CameraFv(int param_1)

{
  _BuildRotationMatrix__5ThingFP10RwMatrix4dfff
            (-(double)*(float *)(param_1 + 0x70),-(double)*(float *)(param_1 + 0x74),
             -(double)*(float *)(param_1 + 0x78),param_1,*(undefined4 *)(param_1 + 0xfe));
  *(undefined4 *)(param_1 + 0x7c) = *(undefined4 *)(param_1 + 100);
  *(undefined4 *)(param_1 + 0x80) = *(undefined4 *)(param_1 + 0x68);
  *(undefined4 *)(param_1 + 0x84) = *(undefined4 *)(param_1 + 0x6c);
  _RwTransformPoint__FP5RwV3dP10RwMatrix4d(param_1 + 0x7c,*(undefined4 *)(param_1 + 0xfe));
  _BuildRotationMatrix__5ThingFP10RwMatrix4dfff
            (-(double)*(float *)(param_1 + 0x70),(double)*(float *)(param_1 + 0x74),
             -(double)*(float *)(param_1 + 0x78),param_1,*(undefined4 *)(param_1 + 0x102));
  return;
}


// ==== .GetRotationParts__6CameraFPfPf @ 10003e00 ====

void .debug::_GetRotationParts__6CameraFPfPf(int param_1,undefined4 *param_2,undefined4 *param_3)

{
  *param_2 = *(undefined4 *)(param_1 + 0x114);
  *param_3 = *(undefined4 *)(param_1 + 0x118);
  return;
}


// ==== .AddToView__6CameraFP5Thing @ 10003e50 ====

void .debug::_AddToView__6CameraFP5Thing(int param_1)

{
  if (*(int *)(param_1 + 0x106) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200();
  }
  return;
}


// ==== .RenderInViewThings__6CameraFv @ 10003ec0 ====

void .debug::_RenderInViewThings__6CameraFv(int param_1)

{
  if (*(int *)(param_1 + 0x106) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x106),PTR_PTR_100aa8e8,param_1);
    _ClearInView__6CameraFv(param_1);
  }
  return;
}


// ==== .ClearInView__6CameraFv @ 10003f50 ====

void .debug::_ClearInView__6CameraFv(int param_1)

{
  if (*(int *)(param_1 + 0x106) != 0) {
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200();
  }
  return;
}


// ==== .GetRelativeRotation__6CameraFv @ 10003fc0 ====

double .debug::_GetRelativeRotation__6CameraFv(int param_1)

{
  return (double)*(float *)(param_1 + 0x124);
}


// ==== .SetFadeIn__6CameraFv @ 10004000 ====

void .debug::_SetFadeIn__6CameraFv(int param_1)

{
  *(undefined1 *)(param_1 + 0x10b) = 1;
  return;
}
