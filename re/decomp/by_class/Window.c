// ==== .__ct__6WindowFv @ 1004bb00 ====

int * .debug::___ct__6WindowFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9GDCObjectFv();
  *param_1 = (int)(ppuVar1 + -0x14a);
  *(undefined2 *)(param_1 + 1) = 0x6e;
  *(undefined2 *)(param_1 + 4) = 0;
  *(undefined2 *)((int)param_1 + 0x12) = 0;
  *(undefined2 *)(param_1 + 5) = 0;
  param_1[6] = 0;
  *(undefined2 *)((int)param_1 + 0x16) = 0;
  *(undefined2 *)(param_1 + 7) = 0xffff;
  return param_1;
}


// ==== .__dt__6WindowFv @ 1004bb90 ====

undefined4 * .debug::___dt__6WindowFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b1ea8;
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .IWindow__6WindowFv @ 1004bc20 ====

void .debug::_IWindow__6WindowFv(undefined4 param_1)

{
  DAT_100b7d90 = param_1;
  return;
}


// ==== .SetCamera__6WindowFP6Camera @ 1004bc60 ====

void .debug::_SetCamera__6WindowFP6Camera(int param_1,longlong param_2)

{
  undefined1 auStack_20 [32];
  
  if (param_2 != 0) {
    *(int *)(param_1 + 0xc) = (int)param_2;
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    FUN_100a3200(param_1,auStack_20);
    _SetViewPort__6CameraFP4Rect(param_2,auStack_20);
  }
  return;
}


// ==== .PrivateRefresh__6WindowFv @ 1004bcf0 ====

void .debug::_PrivateRefresh__6WindowFv(int param_1)

{
  if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
    FUN_100a3200(*(int *)(param_1 + 0xc),1);
  }
  return;
}


// ==== .DrawNumber__6WindowFUlPc @ 1004bd60 ====

void .debug::_DrawNumber__6WindowFUlPc(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined1 auStack_110 [272];
  
  if (DAT_100b7719 != '\0') {
    FUN_100a05e0(auStack_110,s__s____ld_100b1f60,param_3,param_2);
    _DrawDebugString__6WindowFPc(param_1,auStack_110);
  }
  return;
}


// ==== .ClearDebugInfo__6WindowFv @ 1004bdf0 ====

void .debug::_ClearDebugInfo__6WindowFv(int param_1)

{
  *(undefined2 *)(param_1 + 0x16) = 0;
  return;
}


// ==== .DrawDebugString__6WindowFPc @ 1004be30 ====

void .debug::_DrawDebugString__6WindowFPc(int param_1,undefined8 param_2)

{
  undefined1 local_20 [32];
  
  if (DAT_100b7719 != '\0') {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
    FUN_100a3200(param_1,param_2,local_20,4,9,0);
    *(short *)(param_1 + 0x16) = *(short *)(param_1 + 0x16) + 1;
  }
  return;
}


// ==== .CheckClumpClick__6WindowF5Point @ 1004bf00 ====

void .debug::_CheckClumpClick__6WindowF5Point(void)

{
  return;
}


// ==== .DrawDebugThingInfo__6WindowFv @ 1004bf40 ====

void .debug::_DrawDebugThingInfo__6WindowFv(int param_1)

{
  char cVar1;
  
  if (DAT_100b7719 != '\0') {
    cVar1 = _ValidateObjectID__FP9GDCObjects
                      (*(undefined4 *)(param_1 + 0x18),*(undefined2 *)(param_1 + 0x1c));
    if (cVar1 == '\0') {
      *(undefined4 *)(param_1 + 0x18) = 0;
    }
    else {
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x18),param_1);
    }
  }
  return;
}


// ==== .SetDebugThing__6WindowFP5Thing @ 1004bff0 ====

void .debug::_SetDebugThing__6WindowFP5Thing(int param_1,undefined8 param_2)

{
  undefined2 uVar1;
  
  *(int *)(param_1 + 0x18) = (int)param_2;
  if ((int)param_2 != 0) {
    uVar1 = _GetObjectID__9GDCObjectFv(param_2);
    *(undefined2 *)(param_1 + 0x1c) = uVar1;
  }
  return;
}


// ==== .CheckScreenMode__6WindowFs @ 1004c070 ====

short .debug::_CheckScreenMode__6WindowFs(undefined8 param_1,short param_2)

{
  int iVar1;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
  FUN_100a3200(param_1,&local_20);
  iVar1 = (int)(short)(local_1a - local_1e);
  if ((iVar1 < (short)(param_2 * 0xa0)) || ((short)(local_1c - local_20) < (short)(param_2 * 0x32)))
  {
    iVar1 = iVar1 / 0xa0 + (iVar1 >> 0x1f);
    param_2 = (short)iVar1 - (short)(iVar1 >> 0x1f);
  }
  return param_2;
}


// ==== .AttachColorTable__6WindowFv @ 1004c150 ====

void .debug::_AttachColorTable__6WindowFv(void)

{
  return;
}


// ==== .CycleAllColors__6WindowFv @ 1004c190 ====

void .debug::_CycleAllColors__6WindowFv(void)

{
  return;
}


// ==== .CycleIndexes__6WindowFsPs @ 1004c1c0 ====

void .debug::_CycleIndexes__6WindowFsPs(void)

{
  return;
}


// ==== .DrawColorTable__6WindowFv @ 1004c1f0 ====

void .debug::_DrawColorTable__6WindowFv(void)

{
  return;
}


// ==== .DrawNumberAsString__6WindowFUlP4Rect @ 1004c220 ====

void .debug::_DrawNumberAsString__6WindowFUlP4Rect(void)

{
  return;
}


// ==== .DrawString__6WindowFPUc @ 1004c260 ====

void .debug::_DrawString__6WindowFPUc(void)

{
  return;
}


// ==== .DrawString__6WindowFPcP4RectssUc @ 1004c290 ====

void .debug::_DrawString__6WindowFPcP4RectssUc(void)

{
  return;
}


// ==== .EraseWindow__6WindowFv @ 1004c2d0 ====

void .debug::_EraseWindow__6WindowFv(void)

{
  return;
}


// ==== .FrameRect__6WindowFP4Rect @ 1004c300 ====

void .debug::_FrameRect__6WindowFP4Rect(void)

{
  return;
}


// ==== .GetBounds__6WindowFP4Rect @ 1004c330 ====

void .debug::_GetBounds__6WindowFP4Rect(void)

{
  return;
}


// ==== .GetNativeWindowPtr__6WindowFv @ 1004c360 ====

undefined8 .debug::_GetNativeWindowPtr__6WindowFv(void)

{
  return 0;
}


// ==== .GlobalToLocal__6WindowFP5Point @ 1004c3a0 ====

void .debug::_GlobalToLocal__6WindowFP5Point(void)

{
  return;
}


// ==== .LocalToGlobal__6WindowFP5Point @ 1004c3e0 ====

void .debug::_LocalToGlobal__6WindowFP5Point(void)

{
  return;
}


// ==== .InContent__6WindowF5Point @ 1004c420 ====

void .debug::_InContent__6WindowF5Point(undefined8 param_1,undefined4 param_2)

{
  undefined4 uStack0000001c;
  
  uStack0000001c = param_2;
  _SavePort__9OffScreenFv();
                    /* VCALL slot 0xa0: SetTexture | TestBullets | Use */
  FUN_100a3200(param_1);
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
  FUN_100a3200(param_1,&uStack0000001c);
  _RestorePort__9OffScreenFv();
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(param_1,uStack0000001c);
  return;
}


// ==== .Invalidate__6WindowFv @ 1004c4d0 ====

void .debug::_Invalidate__6WindowFv(void)

{
  return;
}


// ==== .IsVisible__6WindowFv @ 1004c500 ====

undefined8 .debug::_IsVisible__6WindowFv(void)

{
  return 0;
}


// ==== .LineTo__6WindowFss @ 1004c530 ====

void .debug::_LineTo__6WindowFss(void)

{
  return;
}


// ==== .LoadColorTable__6WindowFv @ 1004c560 ====

void .debug::_LoadColorTable__6WindowFv(void)

{
  return;
}


// ==== .MakeColorTable__6WindowFv @ 1004c590 ====

void .debug::_MakeColorTable__6WindowFv(void)

{
  return;
}


// ==== .MoveTo__6WindowFss @ 1004c5c0 ====

void .debug::_MoveTo__6WindowFss(void)

{
  return;
}


// ==== .PaintRect__6WindowFP4Rect @ 1004c5f0 ====

void .debug::_PaintRect__6WindowFP4Rect(void)

{
  return;
}


// ==== .PaintWindow__6WindowFv @ 1004c620 ====

void .debug::_PaintWindow__6WindowFv(longlong param_1)

{
  undefined1 auStack_20 [32];
  
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
  FUN_100a3200();
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
  FUN_100a3200(param_1,auStack_20);
                    /* VCALL slot 0xa0: SetTexture | TestBullets | Use */
  FUN_100a3200(param_1);
                    /* VCALL slot 0x88: CheckISpStates | CheckTileObstacles | DrawInsideNumbers |
                       InitMissile | LoadMap | SetBackColor | SetFadeIn | SetFrameBG | zInitFromFile
                       | zProject */
  FUN_100a3200(param_1,param_1 + 0x10);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
  FUN_100a3200(param_1);
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
  FUN_100a3200(param_1);
  return;
}


// ==== .BeginUpdate__6WindowFv @ 1004c6f0 ====

void .debug::_BeginUpdate__6WindowFv(void)

{
  return;
}


// ==== .EndUpdate__6WindowFv @ 1004c720 ====

void .debug::_EndUpdate__6WindowFv(void)

{
  return;
}


// ==== .Refresh__6WindowFv @ 1004c750 ====

void .debug::_Refresh__6WindowFv(undefined8 param_1)

{
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
  FUN_100a3200();
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
  FUN_100a3200(param_1);
  _PrivateRefresh__6WindowFv(param_1);
                    /* VCALL slot 0x74: CheckNeeds | EndUpdate | PickClump | SetAnimation |
                       ShowPausedMessage | TurnToBestDirection */
  FUN_100a3200(param_1);
  return;
}


// ==== .RestoreColors__6WindowFv @ 1004c7e0 ====

void .debug::_RestoreColors__6WindowFv(void)

{
  return;
}


// ==== .SaveColors__6WindowFv @ 1004c810 ====

void .debug::_SaveColors__6WindowFv(void)

{
  return;
}


// ==== .SaveFontInfo__6WindowFv @ 1004c840 ====

void .debug::_SaveFontInfo__6WindowFv(void)

{
  return;
}


// ==== .SetBackColor__6WindowFP8RGBColor @ 1004c870 ====

void .debug::_SetBackColor__6WindowFP8RGBColor(void)

{
  return;
}


// ==== .SetForeColor__6WindowFP8RGBColor @ 1004c8b0 ====

void .debug::_SetForeColor__6WindowFP8RGBColor(void)

{
  return;
}


// ==== .SetTextTraits__6WindowFsss @ 1004c8f0 ====

void .debug::_SetTextTraits__6WindowFsss
               (undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  _SavePort__9OffScreenFv();
                    /* VCALL slot 0xa0: SetTexture | TestBullets | Use */
  FUN_100a3200(param_1);
  _SetTextTraits(param_2,param_3,param_4);
  _RestorePort__9OffScreenFv();
  return;
}


// ==== .StringWidth__6WindowFPUc @ 1004c9b0 ====

undefined8 .debug::_StringWidth__6WindowFPUc(void)

{
  return 0;
}


// ==== .TextMode__6WindowFs @ 1004c9f0 ====

void .debug::_TextMode__6WindowFs(void)

{
  return;
}


// ==== .UpdatePalette__6WindowFv @ 1004ca20 ====

void .debug::_UpdatePalette__6WindowFv(void)

{
  return;
}


// ==== .Use__6WindowFv @ 1004ca50 ====

void .debug::_Use__6WindowFv(void)

{
  return;
}


// ==== .UseBlackPalette__6WindowFv @ 1004ca80 ====

void .debug::_UseBlackPalette__6WindowFv(void)

{
  return;
}


// ==== .RestoreFontInfo__6WindowFv @ 1004cac0 ====

void .debug::_RestoreFontInfo__6WindowFv(void)

{
  return;
}


// ==== .TextBox__6WindowFPclP4Rects @ 1004cb00 ====

void .debug::_TextBox__6WindowFPclP4Rects(void)

{
  return;
}


// ==== .Show__6WindowFv @ 1004cb40 ====

void .debug::_Show__6WindowFv(void)

{
  return;
}


// ==== .Hide__6WindowFv @ 1004cb70 ====

void .debug::_Hide__6WindowFv(void)

{
  return;
}
