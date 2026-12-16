// ==== .__ct__7PGSceneFv @ 10006660 ====

undefined4 * .debug::___ct__7PGSceneFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  uint *puVar2;
  
  ppuVar1 = &_toc;
  ___ct__9HalfSceneFv();
  *param_1 = ppuVar1 + -0xdf2;
  *(undefined2 *)(param_1 + 0x1b) = 0;
  puVar2 = (uint *).glue::GetCTable(0x3e9);
  if (puVar2 != (uint *)0x0) {
    .glue::HLock();
    _Set_Main_ColorTable((ulonglong)*puVar2 + 8);
    .glue::HUnlock(puVar2);
    .glue::ReleaseResource(puVar2);
  }
  return param_1;
}


// ==== .__dt__7PGSceneFv @ 10006720 ====

undefined4 * .debug::___dt__7PGSceneFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100aec08;
    ___dt__9HalfSceneFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .RenderBackground__7PGSceneFv @ 100067b0 ====

void .debug::_RenderBackground__7PGSceneFv(int param_1)

{
  short sVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  undefined1 auStack_20 [2];
  short local_1e;
  short local_1a;
  
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
  uVar2 = FUN_100a3200();
  if ((*(int *)(param_1 + 0x2c) == 0) || ((uVar2 & 0xffffffff) == 0)) {
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
    FUN_100a3200();
  }
  else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(*(int *)(param_1 + 0x2c),auStack_20);
    sVar1 = (short)(((int)(short)(*(short *)(param_1 + 0x5a) - *(short *)(param_1 + 0x56)) -
                    (int)(short)(local_1a - local_1e)) / 2);
    *(short *)(param_1 + 0x6c) = sVar1;
    .glue::OffsetRect(auStack_20,*(short *)(param_1 + 0x56) + sVar1,*(undefined2 *)(param_1 + 0x54))
    ;
    uVar3 = .glue::GetWindowPort(uVar2);
    _DuplicateToWindow__9OffScreenFP13OpaqueGrafPtrP4Rect
              (*(undefined4 *)(param_1 + 0x2c),uVar3,auStack_20);
  }
  return;
}


// ==== .SetRadarOffset__7PGSceneFss @ 100068e0 ====

void .debug::_SetRadarOffset__7PGSceneFss(int param_1,undefined2 param_2,undefined2 param_3)

{
  undefined1 local_20 [4];
  undefined1 local_1c [28];
  
  .glue::OffsetRect(param_1 + 0x44,-*(short *)(param_1 + 0x46),-*(short *)(param_1 + 0x44));
                    /* VCALL slot 0x68: BuildAnimationSequence | CannotBuildPost | DoTurnLeft |
                       HandleOptionMenu | OffsetToView | PaintRect | UseWindow */
  FUN_100a3200(param_1,local_20,local_1c);
  .glue::OffsetRect(param_1 + 0x44,param_2,param_3);
  return;
}


// ==== .OffsetToView__7PGSceneFPlPl @ 100069b0 ====

void .debug::_OffsetToView__7PGSceneFPlPl(int param_1,int *param_2,int *param_3)

{
  *param_2 = (int)*(short *)(param_1 + 0x6c) + *param_2 + (int)*(short *)(param_1 + 0x56);
  *param_3 = *param_3 + (int)*(short *)(param_1 + 0x54);
  return;
}


// ==== .ComputeShiftH__7PGSceneFv @ 10006a10 ====

void .debug::_ComputeShiftH__7PGSceneFv(int param_1)

{
  undefined1 auStack_20 [2];
  short local_1e;
  short local_1a;
  
  if (*(int *)(param_1 + 0x2c) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(*(int *)(param_1 + 0x2c),auStack_20);
    *(short *)(param_1 + 0x6c) =
         (short)(((int)(short)(*(short *)(param_1 + 0x5a) - *(short *)(param_1 + 0x56)) -
                 (int)(short)(local_1a - local_1e)) / 2);
  }
  return;
}


// ==== .SetBackgroundOffset__7PGSceneFss @ 10006ac0 ====

void .debug::_SetBackgroundOffset__7PGSceneFss(undefined8 param_1)

{
  _SetBackgroundOffset__9HalfSceneFss();
  _ComputeShiftH__7PGSceneFv(param_1);
  return;
}


// ==== .SetViewOffset__7PGSceneFsss @ 10006b30 ====

void .debug::_SetViewOffset__7PGSceneFsss(int param_1,short param_2,short param_3,short param_4)

{
  uint uVar1;
  short sVar2;
  ulonglong uVar3;
  short sVar4;
  undefined1 auStack_30 [2];
  short local_2e;
  short local_2a;
  short local_28;
  short local_26;
  short local_24;
  short local_22;
  
  .glue::SetRect(param_1 + 0x54,0,0,(longlong)(short)(param_4 * 0xa0),
                 (longlong)(short)(param_4 * 0x78));
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x10),&local_28);
  sVar2 = _GetCurrentMBarHeight();
  uVar3 = (longlong)(short)(local_22 - local_26) - (longlong)(short)(param_4 * 0xa0);
  uVar1 = (int)((uVar3 & 0xffffffff) >> 0x1f) + (int)uVar3 >> 1;
  sVar4 = (short)uVar1;
  uVar3 = (longlong)(short)((local_24 - local_28) + sVar2) - (longlong)(short)(param_4 * 0x78);
  .glue::OffsetRect(param_1 + 0x54,
                    (short)(((longlong)((int)sVar4 >> 5) +
                             (ulonglong)(sVar4 < 0 && (uVar1 & 0x1f) != 0) & 0xffffffff) << 5),
                    (short)((int)((uVar3 & 0xffffffff) >> 0x1f) + (int)uVar3 >> 1));
  uVar1 = (int)param_4 * (int)param_2;
  sVar4 = *(short *)(param_1 + 0x54) + (short)(param_4 * 0x14 >> 2);
  *(short *)(param_1 + 0x54) = sVar4;
  .glue::OffsetRect(param_1 + 0x3c,
                    (*(short *)(param_1 + 0x56) +
                    (short)((int)uVar1 >> 2) + (ushort)((int)uVar1 < 0 && (uVar1 & 3) != 0)) -
                    *(short *)(param_1 + 0x3e),(sVar4 + param_3) - *(short *)(param_1 + 0x3c));
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x10),auStack_30);
  uVar1 = ((short)(local_2a - local_2e) + -0x280) / 2;
  sVar4 = (short)uVar1;
  *(short *)(param_1 + 0x6c) =
       (short)(((longlong)((int)sVar4 >> 5) + (ulonglong)(sVar4 < 0 && (uVar1 & 0x1f) != 0) &
               0xffffffff) << 5);
  return;
}


// ==== .GetHorizontalShift__7PGSceneFv @ 10006d00 ====

undefined2 .debug::_GetHorizontalShift__7PGSceneFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x6c);
}


// ==== .Render__7PGSceneFP6Camera @ 10006d40 ====

void .debug::_Render__7PGSceneFP6Camera(void)

{
  _Render__9HalfSceneFP6Camera();
  return;
}


// ==== .SetInterlaceMode__7PGSceneFUc @ 10006d90 ====

void .debug::_SetInterlaceMode__7PGSceneFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x6e) = param_2;
  return;
}
