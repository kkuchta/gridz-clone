// ==== .__ct__9OffScreenFv @ 1004fe40 ====

undefined4 * .debug::___ct__9OffScreenFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9GDCObjectFv();
  *param_1 = ppuVar1 + -0xa2;
  *(undefined2 *)(param_1 + 1) = 0x7d;
  param_1[3] = 0;
  param_1[4] = 0;
  *(undefined4 *)((int)param_1 + 0x72) = 0;
  *(undefined1 *)(param_1 + 7) = 0;
  *(undefined4 *)((int)param_1 + 0x16) = 0;
  *(undefined2 *)((int)param_1 + 0x1a) = 0;
  *(undefined2 *)((int)param_1 + 0x76) = 0;
  *(undefined2 *)(param_1 + 0x1e) = 0;
  *(undefined2 *)((int)param_1 + 0x7a) = 0;
  *(undefined2 *)(param_1 + 0x1f) = 0xffff;
  *(undefined2 *)((int)param_1 + 0x7e) = 0xffff;
  *(undefined2 *)(param_1 + 0x20) = 0xffff;
  *(undefined2 *)(param_1 + 0x17) = 0xffff;
  *(undefined2 *)((int)param_1 + 0x86) = 0xffff;
  *(undefined2 *)(param_1 + 0x22) = 0;
  .glue::SetRect((int)param_1 + 0x62,0,0,0,0);
  .glue::SetRect((int)param_1 + 0x6a,0,0,0,0);
  .glue::SetPt((int)param_1 + 0x5e,0,0);
  _SetOffScreenType__9OffScreenFUcUcUcUc(param_1,0,1,0,0);
  *(undefined2 *)(param_1 + 5) = 8;
  return param_1;
}


// ==== .__dt__9OffScreenFv @ 1004ff70 ====

undefined4 * .debug::___dt__9OffScreenFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2148;
    if (param_1[3] != 0) {
      .glue::DebugStr(s__Old_Pre_GWorld_Code_Is_Actually_100b2184);
    }
    if (*(int *)((int)param_1 + 0x16) != 0) {
      .glue::HUnlock();
      .glue::DisposeHandle(*(undefined4 *)((int)param_1 + 0x16));
      *(undefined4 *)((int)param_1 + 0x16) = 0;
      *(undefined2 *)((int)param_1 + 0x1a) = 0;
    }
    if (*(int *)((int)param_1 + 0x72) != 0) {
      FUN_1009d7d0();
      *(undefined4 *)((int)param_1 + 0x72) = 0;
    }
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .IOffScreen__9OffScreenFP4Rect @ 10050060 ====

undefined8 .debug::_IOffScreen__9OffScreenFP4Rect(undefined8 param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
  uVar1 = FUN_100a3200();
  uVar1 = FUN_100a3200(param_1,uVar1,param_2);
  if ((short)uVar1 == 0) {
    _Clear__9OffScreenFv(param_1);
  }
  return uVar1;
}


// ==== .GetPortRect__9OffScreenFP4Rect @ 10050120 ====

void .debug::_GetPortRect__9OffScreenFP4Rect(int param_1,undefined2 *param_2)

{
  if (*(int *)(param_1 + 0xc) == 0) {
    *param_2 = *(undefined2 *)(param_1 + 0x62);
    param_2[1] = *(undefined2 *)(param_1 + 100);
    param_2[2] = *(undefined2 *)(param_1 + 0x66);
    param_2[3] = *(undefined2 *)(param_1 + 0x68);
  }
  else {
    .glue::GetPortBounds(*(int *)(param_1 + 0xc));
  }
  return;
}


// ==== .Erase__9OffScreenFv @ 100501b0 ====

void .debug::_Erase__9OffScreenFv(undefined8 param_1)

{
  undefined1 local_10 [16];
  
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
  FUN_100a3200(param_1,local_10);
  return;
}


// ==== .MatchColors__9OffScreenFP13OpaqueGrafPtr @ 10050220 ====

void .debug::_MatchColors__9OffScreenFP13OpaqueGrafPtr(int param_1,undefined8 param_2)

{
  longlong lVar1;
  undefined4 local_30;
  undefined1 auStack_2c [8];
  undefined1 auStack_24 [36];
  
  if (*(int *)(param_1 + 0xc) != 0) {
    .glue::GetPort(&local_30);
    lVar1 = .glue::GetPalette(0xffffffffffffffff);
    if (lVar1 != 0) {
      .glue::SetPalette(*(undefined4 *)(param_1 + 0xc),lVar1,0);
    }
    .glue::SetPort(param_2);
    .glue::GetBackColor(auStack_2c);
    .glue::GetForeColor(auStack_24);
    .glue::SetPort(*(undefined4 *)(param_1 + 0xc));
    .glue::RGBBackColor(auStack_2c);
    .glue::RGBForeColor(auStack_24);
    .glue::SetPort(local_30);
  }
  return;
}


// ==== .Use__9OffScreenFv @ 10050320 ====

void .debug::_Use__9OffScreenFv(int param_1)

{
  if (*(int *)(param_1 + 0x10) != 0) {
    .glue::SetGDevice();
  }
  if (*(int *)(param_1 + 0xc) != 0) {
    .glue::SetPort();
  }
  return;
}


// ==== .CopyTo__9OffScreenFP9OffScreensP15OpaqueRgnHandle @ 100503a0 ====

void .debug::_CopyTo__9OffScreenFP9OffScreensP15OpaqueRgnHandle
               (int param_1,int param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined2 local_40;
  undefined2 local_3e;
  undefined1 auStack_38 [8];
  undefined1 auStack_30 [48];
  
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200(param_1,auStack_38);
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200(param_2,auStack_30);
  _GetDrawingOffset__9OffScreenFP5Point(param_2,&local_40);
  .glue::OffsetRect(auStack_30,local_3e,local_40);
  if (*(int *)(param_1 + 0xc) == 0) {
    .glue::HLock(*(undefined4 *)(param_1 + 0x16));
    uVar1 = _GetRowBytes__9OffScreenFv(param_1);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar2 = FUN_100a3200(param_1);
    _Copy__9OffScreenFPUcUsP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
              (uVar2,uVar1,*(undefined4 *)(param_2 + 0xc),param_3,auStack_38,auStack_30,param_4,0);
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x16));
  }
  else {
    _Copy__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandle
              (*(int *)(param_1 + 0xc),*(undefined4 *)(param_2 + 0xc),param_3,auStack_38,auStack_30,
               param_4);
  }
  return;
}


// ==== .CopyTo__9OffScreenFP13OpaqueGrafPtrsP4Rect @ 10050500 ====

void .debug::_CopyTo__9OffScreenFP13OpaqueGrafPtrsP4Rect
               (int param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined1 auStack_20 [8];
  undefined1 local_18 [24];
  
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200(param_1,auStack_20);
  if (*(int *)(param_1 + 0xc) == 0) {
    .glue::HLock(*(undefined4 *)(param_1 + 0x16));
    uVar1 = _GetRowBytes__9OffScreenFv(param_1);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar2 = FUN_100a3200(param_1);
    _Copy__9OffScreenFPUcUsP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
              (uVar2,uVar1,param_2,param_3,auStack_20,local_18,0,0);
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x16));
  }
  else {
    _Copy__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandle
              (*(int *)(param_1 + 0xc),param_2,param_3,auStack_20,local_18,0);
  }
  return;
}


// ==== .MakeOffScreen__9OffScreenFP15OpaqueWindowPtrP4Rect @ 10050660 ====

undefined8 .debug::_MakeOffScreen__9OffScreenFP15OpaqueWindowPtrP4Rect(void)

{
  .glue::DebugStr(s__Old_Pre_GWorld_Code_Is_Actually_100b2184 + 0x73);
  return 0;
}


// ==== .CopyTo__9OffScreenFP13OpaqueGrafPtrUc @ 100506e0 ====

void .debug::_CopyTo__9OffScreenFP13OpaqueGrafPtrUc
               (undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  _CopyTo__9OffScreenFP13OpaqueGrafPtrsUc(param_1,param_2,0,param_3);
  return;
}


// ==== .IOffScreen__9OffScreenFPcssUc @ 10050750 ====

undefined8
.debug::_IOffScreen__9OffScreenFPcssUc
          (int param_1,undefined8 param_2,undefined8 param_3,short param_4,ulonglong param_5)

{
  short sVar1;
  short sVar2;
  int iVar3;
  char cVar10;
  undefined2 uVar9;
  undefined4 uVar6;
  int *piVar7;
  ulonglong uVar4;
  uint uVar8;
  undefined8 uVar5;
  short sVar11;
  short sVar12;
  longlong lVar13;
  short sVar14;
  undefined8 uVar15;
  undefined1 local_240 [4];
  short local_23c;
  short local_23a;
  undefined1 local_238 [8];
  undefined1 auStack_230 [256];
  undefined1 auStack_130 [304];
  
  uVar15 = 0;
  if ((short)param_3 == 0) {
    param_3 = 1000;
  }
  FUN_100a0700(auStack_130,param_2);
  _c2pstr(auStack_130);
  sVar14 = (short)param_3;
  cVar10 = _InitFromQuilt__9OffScreenFUlPUcUc(param_1,sVar14,auStack_130,param_5);
  if (cVar10 == '\0') {
    uVar15 = _OpenImageFile__9OffScreenFPc(param_1,param_2);
    if ((short)uVar15 == 0) {
      uVar9 = .glue::Count1Resources(0x50494354);
      *(undefined2 *)(param_1 + 0x5c) = uVar9;
      if (0 < param_4) {
        if (param_4 < *(short *)(param_1 + 0x5c)) {
          *(short *)(param_1 + 0x5c) = param_4;
        }
      }
      if (*(short *)(param_1 + 0x5c) < 1) {
        FUN_100a0700(auStack_230,param_2);
        FUN_100a0770(auStack_230,s___This_file_has_no_PICT_resource_100b22a1);
        _c2pstr(auStack_230);
        uVar9 = .glue::ResError();
        _ErrorTerminate(uVar9,auStack_230);
      }
      else {
        uVar6 = FUN_1009d790(((longlong)*(short *)(param_1 + 0x5c) & 0x1fffffffU) << 3);
        *(undefined4 *)(param_1 + 0x72) = uVar6;
        piVar7 = (int *).glue::Get1Resource(0x50494354,param_3);
        if (piVar7 == (int *)0x0) {
          FUN_100a0700(auStack_230,param_2);
          FUN_100a0770(auStack_230,s___The_First_PICT_Resource_Could_N_100b2273);
          _c2pstr(auStack_230);
          uVar9 = .glue::ResError();
          _ErrorTerminate(uVar9,auStack_230);
        }
        else {
          iVar3 = *piVar7;
          sVar1 = *(short *)(iVar3 + 2);
          sVar12 = *(short *)(iVar3 + 4);
          local_23c = *(short *)(iVar3 + 6);
          local_23a = *(short *)(iVar3 + 8);
          .glue::OffsetRect(local_240,-sVar12,-sVar1);
          if ((param_5 & 0xff) != 0) {
            local_23c = (short)((int)(((longlong)local_23c & 0xffffffffU) >> 0x1f) + (int)local_23c
                               >> 1);
            local_23a = (short)((int)(((longlong)local_23a & 0xffffffffU) >> 0x1f) + (int)local_23a
                               >> 1);
          }
          sVar2 = *(short *)(param_1 + 0x5c);
          uVar15 = _IOffScreen__9OffScreenFP4Rect(param_1,local_238);
          if ((short)uVar15 == 0) {
            *(short *)(param_1 + 0x62) = sVar1;
            *(short *)(param_1 + 100) = sVar12;
            *(short *)(param_1 + 0x66) = local_23c;
            *(short *)(param_1 + 0x68) = local_23a;
            _Use__9OffScreenFv(param_1);
            .glue::TextSize(9);
            lVar13 = 0;
            sVar12 = sVar14;
            for (sVar11 = 0; sVar11 < *(short *)(param_1 + 0x5c); sVar11 = sVar11 + 1) {
              uVar4 = .glue::Get1Resource(0x50494354,sVar12);
              if ((uVar4 & 0xffffffff) == 0) {
                FUN_100a0700(auStack_230,param_2);
                FUN_100a0770(auStack_230,s__Old_Pre_GWorld_Code_Is_Actually_100b2184 + 0xa1);
                _c2pstr(auStack_230);
                uVar9 = .glue::ResError();
                _ErrorTerminate(uVar9,auStack_230);
                break;
              }
              .glue::DrawPicture(uVar4,local_240);
              _FindImageRect__9OffScreenFP4RectP4Rect
                        (param_1,local_240,(ulonglong)*(uint *)(param_1 + 0x72) + lVar13);
              .glue::OffsetRect(local_240,0,local_23c - sVar1);
              sVar12 = sVar12 + 1;
              lVar13 = lVar13 + 8;
            }
            if (DAT_100b7c60 != 0) {
              _AddPatch__5QuiltFUlUlPUcPvUl
                        (DAT_100b7c60,0x66726d73,sVar14,auStack_130,*(undefined4 *)(param_1 + 0x72),
                         ((longlong)*(short *)(param_1 + 0x5c) & 0x1fffffffU) << 3);
              uVar8 = _GetRowBytes__9OffScreenFv(param_1);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
              uVar5 = FUN_100a3200(param_1);
              _AddPatch__5QuiltFUlUlPUcPvUl
                        (DAT_100b7c60,0x50494354,sVar14,auStack_130,uVar5,
                         (longlong)(int)(short)(local_23c * sVar2) * (longlong)(int)(uVar8 & 0xffff)
                        );
            }
          }
          else {
            FUN_100a0700(auStack_230,param_2);
            FUN_100a0770(auStack_230,s___A_picture_port_could_not_be_al_100b224b);
            _c2pstr(auStack_230);
            uVar9 = .glue::MemError();
            _ErrorTerminate(uVar9,auStack_230);
          }
        }
      }
      _CloseImageFile__9OffScreenFv(param_1);
    }
    else {
      uVar15 = .glue::ResError();
    }
  }
  _ComputeMinimumTrimRect__9OffScreenFv(param_1);
  return uVar15;
}


// ==== .MatchFileName__9OffScreenFll @ 10050be0 ====

ulonglong .debug::_MatchFileName__9OffScreenFll(ulonglong param_1)

{
  int iVar1;
  
  iVar1 = FUN_100a07a0(param_1 + 0x1c);
  return param_1 & -(ulonglong)(iVar1 == 0);
}


// ==== .CopyTo__9OffScreenFP13OpaqueGrafPtrsP4Rects @ 10050c60 ====

void .debug::_CopyTo__9OffScreenFP13OpaqueGrafPtrsP4Rects
               (int param_1,ulonglong param_2,undefined8 param_3,undefined8 param_4,
               undefined8 param_5)

{
  undefined **ppuVar1;
  char cVar5;
  longlong lVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined1 auStack_30 [8];
  undefined1 local_28 [40];
  
  ppuVar1 = &_toc;
  _BuildSourceRect__9OffScreenFP4Rects(param_1,auStack_30,param_5);
  if ((param_2 & 0xffffffff) == 0) {
    if (*(char *)((int)ppuVar1 + -0x3241) != '\0') {
                    /* VCALL slot 0x54: DoDistortedMove | DoMethod | GetField | HasConnectionFailed
                       | IsVisible | ReadyFrame | SetBackgroundOffset | SetTileLocation | StartDrag
                        */
      cVar5 = FUN_100a3200();
      if ((cVar5 != '\0') && (lVar2 = _GetCurrentScreenDevice(), lVar2 != 0)) {
        if (*(int *)(param_1 + 0xc) == 0) {
          .glue::HLock(*(undefined4 *)(param_1 + 0x16));
          uVar3 = _GetRowBytes__9OffScreenFv(param_1);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
          uVar4 = FUN_100a3200(param_1);
          _Copy__9OffScreenFPUcUsPP7GDevicesP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
                    (param_1,uVar4,uVar3,lVar2,param_3,auStack_30,local_28,0);
          .glue::HUnlock(*(undefined4 *)(param_1 + 0x16));
        }
        else {
          _Copy__9OffScreenFP13OpaqueGrafPtrPP7GDevicesP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
                    (param_1,*(int *)(param_1 + 0xc),lVar2,param_3,auStack_30,local_28,0,0);
        }
      }
    }
  }
  else if (*(int *)(param_1 + 0xc) == 0) {
    .glue::HLock(*(undefined4 *)(param_1 + 0x16));
    uVar3 = _GetRowBytes__9OffScreenFv(param_1);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar4 = FUN_100a3200(param_1);
    _Copy__9OffScreenFPUcUsP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
              (uVar4,uVar3,param_2,param_3,auStack_30,local_28,0,0);
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x16));
  }
  else {
    _Copy__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
              (*(int *)(param_1 + 0xc),param_2,param_3,auStack_30,local_28,0,0,0);
  }
  return;
}


// ==== .CopyTo__9OffScreenFP9OffScreensP4Rect @ 10050ea0 ====

void .debug::_CopyTo__9OffScreenFP9OffScreensP4Rect(int param_1,int param_2,undefined8 param_3)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined2 local_30;
  undefined2 local_2e;
  undefined1 auStack_28 [8];
  undefined1 local_20 [32];
  
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200(param_1,auStack_28);
  _GetDrawingOffset__9OffScreenFP5Point(param_2,&local_30);
  .glue::OffsetRect(local_20,local_2e,local_30);
  if (*(int *)(param_1 + 0xc) == 0) {
    .glue::HLock(*(undefined4 *)(param_1 + 0x16));
    uVar1 = _GetRowBytes__9OffScreenFv(param_1);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar2 = FUN_100a3200(param_1);
    _Copy__9OffScreenFPUcUsP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
              (uVar2,uVar1,*(undefined4 *)(param_2 + 0xc),param_3,auStack_28,local_20,0,0);
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x16));
  }
  else {
    _Copy__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandle
              (*(int *)(param_1 + 0xc),*(undefined4 *)(param_2 + 0xc),param_3,auStack_28,local_20,0)
    ;
  }
  return;
}


// ==== .Clear__9OffScreenFv @ 10051010 ====

void .debug::_Clear__9OffScreenFv(longlong param_1)

{
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
  FUN_100a3200(param_1,param_1 + 0x7c);
  return;
}


// ==== .GetFrameRect__9OffScreenFsP4Rect @ 10051070 ====

void .debug::_GetFrameRect__9OffScreenFsP4Rect(int param_1,short param_2,undefined2 *param_3)

{
  *param_3 = *(undefined2 *)(param_1 + 0x6a);
  param_3[1] = *(undefined2 *)(param_1 + 0x6c);
  param_3[2] = *(undefined2 *)(param_1 + 0x6e);
  param_3[3] = *(undefined2 *)(param_1 + 0x70);
  .glue::OffsetRect(param_3,0,*(short *)(param_1 + 0x66) * param_2);
  return;
}


// ==== .GetNumFrames__9OffScreenFv @ 10051110 ====

undefined2 .debug::_GetNumFrames__9OffScreenFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x5c);
}


// ==== .CopyTo__9OffScreenFP9OffScreensP4Rects @ 10051150 ====

void .debug::_CopyTo__9OffScreenFP9OffScreensP4Rects
               (int param_1,undefined8 param_2,short param_3,short *param_4,undefined8 param_5)

{
  bool bVar1;
  bool bVar2;
  short sVar3;
  short sVar4;
  ulonglong uVar5;
  longlong lVar6;
  uint uVar8;
  longlong lVar7;
  uint uVar9;
  longlong lVar10;
  longlong lVar11;
  int iVar12;
  longlong lVar13;
  longlong lVar14;
  uint local_7c;
  undefined2 local_50;
  undefined2 local_4e;
  short local_48;
  short local_46;
  short local_44;
  short local_42;
  short local_40;
  short local_3e;
  short local_3c;
  short local_3a;
  short local_38;
  short local_36;
  short local_34;
  short local_32;
  
  if (param_4[3] == param_4[1]) {
    return;
  }
  if (param_4[2] == *param_4) {
    return;
  }
  _BuildSourceRect__9OffScreenFP4Rects(param_1,&local_48,param_5);
  sVar4 = *param_4;
  sVar3 = param_4[1];
  local_34 = param_4[2];
  local_32 = param_4[3];
  _GetDrawingOffset__9OffScreenFP5Point(param_2,&local_50);
  .glue::OffsetRect(&local_38,local_4e,local_50);
  bVar1 = local_32 < sVar3;
  local_36 = sVar3;
  if (bVar1) {
    local_36 = local_32;
    local_32 = sVar3;
  }
  bVar2 = local_34 < sVar4;
  local_38 = sVar4;
  if (bVar2) {
    local_38 = local_34;
    local_34 = sVar4;
  }
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200(param_2,&local_40);
  if (local_36 < local_3e) {
    sVar4 = local_3e - local_36;
    if (bVar1) {
      local_42 = local_42 -
                 (short)(((int)sVar4 * ((int)local_42 - (int)local_46)) /
                        ((int)local_32 - (int)local_36));
    }
    else {
      local_46 = local_46 +
                 (short)(((int)sVar4 * ((int)local_42 - (int)local_46)) /
                        ((int)local_32 - (int)local_36));
    }
    local_36 = local_36 + sVar4;
  }
  if (local_3a < local_32) {
    sVar4 = local_32 - local_3a;
    if (bVar1) {
      local_46 = local_46 +
                 (short)(((int)sVar4 * ((int)local_42 - (int)local_46)) /
                        ((int)local_32 - (int)local_36));
    }
    else {
      local_42 = local_42 -
                 (short)(((int)sVar4 * ((int)local_42 - (int)local_46)) /
                        ((int)local_32 - (int)local_36));
    }
    local_32 = local_32 - sVar4;
  }
  if (local_38 < local_40) {
    sVar4 = local_40 - local_38;
    if (bVar2) {
      local_44 = local_44 -
                 (short)(((int)sVar4 * ((int)local_44 - (int)local_48)) /
                        ((int)local_34 - (int)local_38));
    }
    else {
      local_48 = local_48 +
                 (short)(((int)sVar4 * ((int)local_44 - (int)local_48)) /
                        ((int)local_34 - (int)local_38));
    }
    local_38 = local_38 + sVar4;
  }
  if (local_3c < local_34) {
    sVar4 = local_34 - local_3c;
    if (bVar2) {
      local_48 = local_48 +
                 (short)(((int)sVar4 * ((int)local_44 - (int)local_48)) /
                        ((int)local_34 - (int)local_38));
    }
    else {
      local_44 = local_44 -
                 (short)(((int)sVar4 * ((int)local_44 - (int)local_48)) /
                        ((int)local_34 - (int)local_38));
    }
    local_34 = local_34 - sVar4;
  }
  lVar10 = (longlong)local_42 - (longlong)local_46;
  lVar13 = (longlong)local_44 - (longlong)local_48;
  lVar11 = (longlong)local_32 - (longlong)local_36;
  lVar14 = (longlong)local_34 - (longlong)local_38;
  if (lVar10 < 1) {
    return;
  }
  iVar12 = (int)lVar11;
  if (iVar12 < 1) {
    return;
  }
  if ((int)lVar13 < 1) {
    return;
  }
  if ((int)lVar14 < 1) {
    return;
  }
  if (*(int *)(param_1 + 0x16) != 0) {
    .glue::HLock();
  }
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
  lVar6 = FUN_100a3200(param_1);
  uVar8 = _GetRowBytes__9OffScreenFv(param_1);
  uVar8 = uVar8 & 0xffff;
  lVar6 = lVar6 + (longlong)local_46 + (longlong)(int)local_48 * (longlong)(int)uVar8;
  lVar7 = FUN_100a3200(param_2);
  uVar5 = (ulonglong)local_7c;
  uVar9 = _GetRowBytes__9OffScreenFv(param_2);
  if (param_3 != 0x524) {
    if (param_3 < 0x524) {
      if (param_3 != 0x224) {
        if (param_3 < 0x224) {
          if (param_3 == 0x24) {
            if (bVar1) {
              _ScalePixMapTransparentHFlip__FiiiPUciiiPUc(lVar10,lVar13,uVar8,lVar6,lVar11,lVar14);
            }
            else if (iVar12 < 4) {
              _ScalePixMapTransparent__FiiiPUciiiPUc(lVar10,lVar13,uVar8,lVar6,lVar11,lVar14);
            }
            else {
              FUN_100a3200(lVar10,lVar13,uVar8,lVar6,lVar11,lVar14);
            }
            goto LAB_10051740;
          }
          if ((param_3 < 0x24) && (param_3 == 0)) {
            if (((int)lVar10 == iVar12) && ((int)lVar13 == (int)lVar14)) {
              FUN_100a3200(uVar8,lVar6,lVar11,lVar14,uVar9 & 0xffff,
                           lVar7 + (longlong)local_36 +
                                   (longlong)(int)local_38 * (longlong)(int)(uVar9 & 0xffff));
            }
            else {
              _ScalePixMapCopy(lVar10,lVar13,uVar8,lVar6,lVar11,lVar14);
            }
            goto LAB_10051740;
          }
        }
        else if ((param_3 == 0x424) || ((param_3 < 0x424 && (param_3 == 0x324)))) goto LAB_10051614;
        goto LAB_1005172c;
      }
    }
    else if (param_3 != 0x824) {
      if (param_3 < 0x824) {
        if ((param_3 == 0x724) || ((param_3 < 0x724 && (param_3 == 0x624)))) goto LAB_10051614;
      }
      else if ((param_3 == 0xa24) || ((param_3 < 0xa24 && (param_3 == 0x924)))) goto LAB_10051614;
LAB_1005172c:
      _ErrorTerminate(param_3,uVar5 - 0xe8);
      goto LAB_10051740;
    }
  }
LAB_10051614:
  if (bVar1) {
    _ScalePixMapTransparentHFlipReMap__FiiiPUciiiPUcs(lVar10,lVar13,uVar8,lVar6,lVar11,lVar14);
  }
  else if (iVar12 < 4) {
    _ScalePixMapTransparentReMap__FiiiPUciiiPUcs(lVar10,lVar13,uVar8,lVar6,lVar11,lVar14);
  }
  else {
    FUN_100a3200(lVar10,lVar13,uVar8,lVar6,lVar11,lVar14);
  }
LAB_10051740:
  if (*(int *)(param_1 + 0x16) != 0) {
    .glue::HUnlock();
  }
  return;
}


// ==== .EraseToColor__9OffScreenFP8RGBColor @ 100517b0 ====

void .debug::_EraseToColor__9OffScreenFP8RGBColor(int param_1,undefined8 param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  uint uVar3;
  uint *puVar4;
  longlong lVar5;
  uint uVar6;
  ulonglong uVar7;
  undefined4 local_20 [2];
  short local_18 [2];
  short local_14;
  
  if (*(int *)(param_1 + 0xc) != 0) {
    .glue::GetPort(local_20);
    .glue::SetPort(*(undefined4 *)(param_1 + 0xc));
    uVar2 = .glue::Color2Index(param_2);
    uVar6 = (uint)((uVar2 & 0xff) << 0x18) |
            (uint)((uVar2 & 0xffffffff) << 8) & 0xff00 |
            (uint)((uVar2 & 0xffffffff) << 0x10) & 0xff0000 | (uint)(uVar2 & 0xff);
    .glue::GetPortBounds(*(undefined4 *)(param_1 + 0xc),local_18);
    uVar3 = _GetRowBytes__9OffScreenFv(param_1);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    puVar4 = (uint *)FUN_100a3200(param_1);
    uVar2 = ((longlong)(int)(short)(local_14 - local_18[0]) * (longlong)(int)(uVar3 & 0xffff) &
            0xffffffffU) >> 2;
    lVar5 = 0;
    if (uVar2 != 0) {
      uVar3 = (uint)uVar2;
      if (8 < uVar3) {
        uVar7 = (uVar2 - 1 & 0xffffffff) >> 3;
        if (0 < (int)(uVar3 - 8)) {
          do {
            *puVar4 = uVar6;
            lVar5 = lVar5 + 8;
            puVar4[1] = uVar6;
            puVar4[2] = uVar6;
            puVar4[3] = uVar6;
            puVar4[4] = uVar6;
            puVar4[5] = uVar6;
            puVar4[6] = uVar6;
            puVar4[7] = uVar6;
            puVar4 = puVar4 + 8;
            uVar7 = uVar7 - 1;
          } while (uVar7 != 0);
        }
      }
      lVar1 = uVar2 - lVar5;
      if ((int)lVar5 < (int)uVar3) {
        do {
          *puVar4 = uVar6;
          puVar4 = puVar4 + 1;
          lVar1 = lVar1 + -1;
        } while (lVar1 != 0);
      }
    }
    .glue::SetPort(local_20[0]);
  }
  return;
}


// ==== .CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen @ 10051940 ====

void .debug::_CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen
               (int param_1,int param_2,undefined8 param_3,undefined8 param_4,undefined8 param_5,
               undefined8 param_6,int param_7)

{
  uint uVar1;
  undefined4 *puVar5;
  longlong lVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined2 local_40;
  undefined2 local_3e;
  undefined1 auStack_38 [8];
  undefined1 local_30 [48];
  
  if (*(int *)(param_2 + 0xc) == 0) {
    _ErrorTerminate(0xffffffffffffffff,&DAT_100b2302);
  }
  else {
    _BuildSourceRect__9OffScreenFP4Rects(param_1,auStack_38,param_5);
    _GetDrawingOffset__9OffScreenFP5Point(param_2,&local_40);
    .glue::OffsetRect(local_30,local_3e,local_40);
    puVar5 = (undefined4 *).glue::GetPortPixMap(*(undefined4 *)(param_2 + 0xc));
    uVar1 = *(uint *)*puVar5;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    lVar2 = FUN_100a3200(param_2);
    if (*(int *)(param_1 + 0xc) == 0) {
      .glue::HLock(*(undefined4 *)(param_1 + 0x16));
      uVar3 = _GetRowBytes__9OffScreenFv(param_1);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      uVar4 = FUN_100a3200(param_1);
      _Copy__9OffScreenFPUcUsP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
                (uVar4,uVar3,*(undefined4 *)(param_2 + 0xc),param_3,auStack_38,local_30,0,
                 lVar2 - (ulonglong)uVar1);
      .glue::HUnlock(*(undefined4 *)(param_1 + 0x16));
    }
    else {
      _Copy__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
                (*(int *)(param_1 + 0xc),*(undefined4 *)(param_2 + 0xc),param_3,auStack_38,local_30,
                 0,lVar2 - (ulonglong)uVar1,*(undefined4 *)(param_7 + 0xc));
    }
  }
  return;
}


// ==== .Copy__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr @ 10051b10 ====

void .debug::
     _Copy__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
               (undefined8 param_1,undefined8 param_2,short param_3,short *param_4,short *param_5,
               undefined8 param_6,short param_7,undefined8 param_8)

{
  bool bVar1;
  bool bVar2;
  short sVar3;
  uint uVar4;
  uint uVar5;
  short sVar6;
  int *piVar7;
  int *piVar8;
  longlong lVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  int iVar13;
  longlong lVar14;
  longlong lVar15;
  uint local_7c;
  short local_48;
  short local_46;
  short local_44;
  short local_42;
  
  if (param_5[3] == param_5[1]) {
    return;
  }
  if (param_5[2] == *param_5) {
    return;
  }
  .glue::GetPortBounds(param_2,&local_48);
  sVar3 = param_5[3];
  bVar1 = sVar3 < param_5[1];
  if (bVar1) {
    param_5[3] = param_5[1];
    param_5[1] = sVar3;
  }
  sVar3 = param_5[2];
  bVar2 = sVar3 < *param_5;
  if (bVar2) {
    param_5[2] = *param_5;
    *param_5 = sVar3;
  }
  sVar3 = param_5[1];
  if (sVar3 < (short)(local_46 + param_7)) {
    sVar6 = (local_46 + param_7) - sVar3;
    if (bVar1) {
      param_4[3] = param_4[3] -
                   (short)(((int)sVar6 * ((int)param_4[3] - (int)param_4[1])) /
                          ((int)param_5[3] - (int)sVar3));
    }
    else {
      param_4[1] = param_4[1] +
                   (short)(((int)sVar6 * ((int)param_4[3] - (int)param_4[1])) /
                          ((int)param_5[3] - (int)sVar3));
    }
    param_5[1] = param_5[1] + sVar6;
  }
  sVar3 = param_5[3];
  if ((short)(local_42 + param_7) < sVar3) {
    sVar6 = sVar3 - (local_42 + param_7);
    if (bVar1) {
      param_4[1] = param_4[1] +
                   (short)(((int)sVar6 * ((int)param_4[3] - (int)param_4[1])) /
                          ((int)sVar3 - (int)param_5[1]));
    }
    else {
      param_4[3] = param_4[3] -
                   (short)(((int)sVar6 * ((int)param_4[3] - (int)param_4[1])) /
                          ((int)sVar3 - (int)param_5[1]));
    }
    param_5[3] = param_5[3] - sVar6;
  }
  sVar3 = *param_5;
  if (sVar3 < local_48) {
    sVar6 = local_48 - sVar3;
    if (bVar2) {
      param_4[2] = param_4[2] -
                   (short)(((int)sVar6 * ((int)param_4[2] - (int)*param_4)) /
                          ((int)param_5[2] - (int)sVar3));
    }
    else {
      *param_4 = *param_4 +
                 (short)(((int)sVar6 * ((int)param_4[2] - (int)*param_4)) /
                        ((int)param_5[2] - (int)sVar3));
    }
    *param_5 = *param_5 + sVar6;
  }
  sVar3 = param_5[2];
  if (local_44 < sVar3) {
    sVar6 = sVar3 - local_44;
    if (bVar2) {
      *param_4 = *param_4 +
                 (short)(((int)sVar6 * ((int)param_4[2] - (int)*param_4)) /
                        ((int)sVar3 - (int)*param_5));
    }
    else {
      param_4[2] = param_4[2] -
                   (short)(((int)sVar6 * ((int)param_4[2] - (int)*param_4)) /
                          ((int)sVar3 - (int)*param_5));
    }
    param_5[2] = param_5[2] - sVar6;
  }
  piVar7 = (int *).glue::GetPortPixMap(param_1);
  piVar8 = (int *).glue::GetPortPixMap(param_2);
  uVar4 = (int)*(short *)((uint *)*piVar8 + 1) & 0x3fff;
  uVar5 = (int)*(short *)((uint *)*piVar7 + 1) & 0x3fff;
  lVar11 = (longlong)param_4[3] - (longlong)param_4[1];
  lVar9 = (ulonglong)*(uint *)*piVar7 +
          (longlong)param_4[1] + (longlong)(int)*param_4 * (longlong)(int)uVar5;
  lVar10 = (ulonglong)*(uint *)*piVar8 +
           (longlong)param_5[1] + (longlong)(int)*param_5 * (longlong)(int)uVar4;
  lVar12 = (longlong)param_5[3] - (longlong)param_5[1];
  lVar14 = (longlong)param_4[2] - (longlong)*param_4;
  lVar15 = (longlong)param_5[2] - (longlong)*param_5;
  if (lVar11 < 1) {
    return;
  }
  iVar13 = (int)lVar12;
  if (iVar13 < 1) {
    return;
  }
  if ((int)lVar14 < 1) {
    return;
  }
  if ((int)lVar15 < 1) {
    return;
  }
  if (param_3 != 0x424) {
    if (param_3 < 0x424) {
      if (param_3 == 0x100) {
        _PixMapSkew__FiiiPUciiiPUcl(lVar11,lVar14,uVar5,lVar9,lVar12,lVar15,uVar4,lVar10);
        return;
      }
      if (param_3 < 0x100) {
        if (param_3 == 0x24) {
          if (bVar1) {
            _ScalePixMapTransparentHFlip__FiiiPUciiiPUc
                      (lVar11,lVar14,uVar5,lVar9,lVar12,lVar15,uVar4,lVar10);
            return;
          }
          if (iVar13 < 4) {
            _ScalePixMapTransparent__FiiiPUciiiPUc
                      (lVar11,lVar14,uVar5,lVar9,lVar12,lVar15,uVar4,lVar10);
            return;
          }
          FUN_100a3200(lVar11,lVar14,uVar5,lVar9,lVar12,lVar15,uVar4,lVar10);
          return;
        }
        if (param_3 < 0x24) {
          if (param_3 == 0) {
            if (((int)lVar11 == iVar13) && ((int)lVar14 == (int)lVar15)) {
              FUN_100a3200(uVar5,lVar9,lVar12,lVar15,uVar4,lVar10);
              return;
            }
            _ScalePixMapCopy(lVar11,lVar14,uVar5,lVar9,lVar12,lVar15,uVar4,lVar10);
            return;
          }
        }
        else if (param_3 == 0xa4) {
          .glue::GetPortPixMap(param_8);
          _ScalePixMapTransparentNormalToDepth__FiiiPUciiiPUcUcPUc
                    (lVar11,lVar14,uVar5,lVar9,lVar12,lVar15,uVar4,lVar10);
          return;
        }
      }
      else if ((param_3 == 0x324) || ((param_3 < 0x324 && (param_3 == 0x224)))) goto LAB_10051fa0;
      goto LAB_10052168;
    }
    if (param_3 != 0x824) {
      if (param_3 < 0x824) {
        if (param_3 != 0x624) {
          if (param_3 < 0x624) {
            if (param_3 != 0x524) {
LAB_10052168:
              _ErrorTerminate(param_3,(ulonglong)local_7c - 0xe8);
              return;
            }
          }
          else if (param_3 != 0x724) goto LAB_10052168;
        }
      }
      else if ((param_3 != 0xa24) && ((0xa23 < param_3 || (param_3 != 0x924)))) goto LAB_10052168;
    }
  }
LAB_10051fa0:
  if (bVar1) {
    _ScalePixMapTransparentHFlipReMap__FiiiPUciiiPUcs
              (lVar11,lVar14,uVar5,lVar9,lVar12,lVar15,uVar4,lVar10);
  }
  else if (iVar13 < 4) {
    _ScalePixMapTransparentReMap__FiiiPUciiiPUcs
              (lVar11,lVar14,uVar5,lVar9,lVar12,lVar15,uVar4,lVar10);
  }
  else {
    FUN_100a3200(lVar11,lVar14,uVar5,lVar9,lVar12,lVar15,uVar4,lVar10);
  }
  return;
}


// ==== .CopyTo__9OffScreenFP13OpaqueGrafPtrsUc @ 10052210 ====

void .debug::_CopyTo__9OffScreenFP13OpaqueGrafPtrsUc(int param_1)

{
  if (DAT_100b7718 == '\0') {
    _CopyEveryScanLine16__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrs
              (*(undefined4 *)(param_1 + 0xc));
  }
  else {
    _CopyEveryOtherScanLine16__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsUc
              (*(undefined4 *)(param_1 + 0xc));
  }
  return;
}


// ==== .BuildSourceRect__9OffScreenFP4Rects @ 100522a0 ====

void .debug::_BuildSourceRect__9OffScreenFP4Rects(int param_1,short *param_2,undefined8 param_3)

{
  undefined **ppuVar1;
  undefined8 uVar2;
  undefined **local_4c;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  
  *param_2 = *(short *)(param_1 + 0x6a);
  param_2[1] = *(short *)(param_1 + 0x6c);
  param_2[2] = *(short *)(param_1 + 0x6e);
  param_2[3] = *(short *)(param_1 + 0x70);
  ppuVar1 = &_toc;
  if (*(char *)(param_1 + 0x82) != '\0') {
    *param_2 = *(short *)(param_1 + 0x6a);
    param_2[1] = *(short *)(param_1 + 0x6c);
    param_2[2] = *(short *)(param_1 + 0x6e);
    param_2[3] = *(short *)(param_1 + 0x70);
    .glue::OffsetRect(param_2,0,*(short *)(param_1 + 0x66) * (short)param_3);
    ppuVar1 = local_4c;
  }
  if (*(char *)(param_1 + 0x85) != '\0') {
    uVar2 = _GetScene__4GameFv(ppuVar1[0x14d4]);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200(uVar2,&local_20);
    param_2[3] = param_2[1] + (local_1a - local_1e);
    param_2[2] = *param_2 + (short)(((int)local_1c - (int)local_20) / 2);
    .glue::OffsetRect(param_2,param_3,0);
  }
  return;
}


// ==== .SetOffScreenType__9OffScreenFUcUcUcUc @ 10052400 ====

void .debug::_SetOffScreenType__9OffScreenFUcUcUcUc
               (int param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4,
               undefined1 param_5)

{
  *(undefined1 *)(param_1 + 0x83) = param_2;
  *(undefined1 *)(param_1 + 0x82) = param_3;
  *(undefined1 *)(param_1 + 0x85) = param_4;
  *(undefined1 *)(param_1 + 0x84) = param_5;
  return;
}


// ==== .Copy__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandle @ 10052450 ====

void .debug::_Copy__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandle(void)

{
  _Copy__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
            ();
  return;
}


// ==== .CopyEveryOtherScanLine16__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsUc @ 100524e0 ====

void .debug::_CopyEveryOtherScanLine16__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsUc
               (undefined8 param_1,undefined8 param_2,short param_3,char param_4)

{
  uint *puVar1;
  undefined4 uVar2;
  ulonglong uVar3;
  int *piVar5;
  int *piVar6;
  ulonglong uVar4;
  short sVar7;
  short sVar8;
  ulonglong uVar9;
  undefined4 *puVar11;
  ulonglong uVar10;
  longlong lVar12;
  undefined4 *puVar14;
  longlong lVar13;
  uint uVar15;
  short local_38 [2];
  short local_34;
  undefined1 auStack_30 [48];
  
  .glue::GetPortBounds(param_1,local_38);
  piVar5 = (int *).glue::GetPortPixMap(param_1);
  piVar6 = (int *).glue::GetPortPixMap(param_2);
  puVar1 = (uint *)*piVar6;
  uVar3 = (ulonglong)*(short *)(puVar1 + 1);
  uVar4 = (ulonglong)*(short *)((uint *)*piVar5 + 1);
  uVar15 = (uint)((uVar3 & 0xffffffff) >> 4) & 0x3ff;
  if ((uVar4 & 0x3fff) < (uVar3 & 0x3fff)) {
    uVar15 = (uint)((uVar4 & 0x3fff) >> 4);
  }
  uVar9 = (ulonglong)*(uint *)*piVar5;
  uVar10 = (uVar3 & 0x3fff) >> 4;
  lVar12 = (ulonglong)*puVar1 + uVar10 * 0x140 +
           ((longlong)(int)param_3 * (longlong)(int)uVar10 & 0xfffffffU) * 0x10;
  if (param_4 == '\0') {
    lVar12 = lVar12 + uVar10 * 0x10;
  }
  uVar2 = *(undefined4 *)((int)puVar1 + 6);
  .glue::GetPortBounds(param_2,auStack_30);
  _MakeRectGlobal(auStack_30);
  _MyShieldCursor(auStack_30,uVar2);
  for (sVar8 = 0; (int)sVar8 < (int)((int)local_34 - (int)local_38[0] & 0xffffU); sVar8 = sVar8 + 1)
  {
    sVar7 = 0;
    if (uVar15 != 0) {
      uVar10 = uVar9;
      lVar13 = lVar12;
      if (8 < uVar15) {
        for (; (int)sVar7 < (int)(uVar15 - 8); sVar7 = sVar7 + 8) {
          puVar11 = (undefined4 *)uVar10;
          puVar14 = (undefined4 *)lVar13;
          *puVar14 = *puVar11;
          puVar14[1] = puVar11[1];
          puVar14[2] = puVar11[2];
          puVar14[3] = puVar11[3];
          puVar14[4] = puVar11[4];
          puVar14[5] = puVar11[5];
          puVar14[6] = puVar11[6];
          puVar14[7] = puVar11[7];
          puVar14[8] = puVar11[8];
          puVar14[9] = puVar11[9];
          puVar14[10] = puVar11[10];
          puVar14[0xb] = puVar11[0xb];
          puVar14[0xc] = puVar11[0xc];
          puVar14[0xd] = puVar11[0xd];
          puVar14[0xe] = puVar11[0xe];
          puVar14[0xf] = puVar11[0xf];
          puVar14[0x10] = puVar11[0x10];
          puVar14[0x11] = puVar11[0x11];
          puVar14[0x12] = puVar11[0x12];
          puVar14[0x13] = puVar11[0x13];
          puVar14[0x14] = puVar11[0x14];
          puVar14[0x15] = puVar11[0x15];
          puVar14[0x16] = puVar11[0x16];
          puVar14[0x17] = puVar11[0x17];
          puVar14[0x18] = puVar11[0x18];
          puVar14[0x19] = puVar11[0x19];
          puVar14[0x1a] = puVar11[0x1a];
          puVar14[0x1b] = puVar11[0x1b];
          puVar14[0x1c] = puVar11[0x1c];
          puVar14[0x1d] = puVar11[0x1d];
          puVar14[0x1e] = puVar11[0x1e];
          puVar14[0x1f] = puVar11[0x1f];
          uVar10 = uVar10 + 0x80;
          lVar13 = lVar13 + 0x80;
        }
      }
      for (; (int)sVar7 < (int)uVar15; sVar7 = sVar7 + 1) {
        puVar11 = (undefined4 *)uVar10;
        puVar14 = (undefined4 *)lVar13;
        *puVar14 = *puVar11;
        puVar14[1] = puVar11[1];
        puVar14[2] = puVar11[2];
        puVar14[3] = puVar11[3];
        uVar10 = uVar10 + 0x10;
        lVar13 = lVar13 + 0x10;
      }
    }
    uVar9 = uVar9 + (uVar4 & 0x3ff0);
    lVar12 = lVar12 + (ulonglong)(uint)((int)((uVar3 & 0x3fff) << 1) >> 4) * 0x10;
  }
  _MyUnShieldCursor();
  return;
}


// ==== .CopyTo__9OffScreenFP9OffScreensl @ 10052810 ====

void .debug::_CopyTo__9OffScreenFP9OffScreensl
               (int param_1,int param_2,undefined8 param_3,longlong param_4)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined2 local_40;
  undefined2 local_3e;
  undefined1 auStack_38 [8];
  undefined1 auStack_30 [48];
  
  if (0xb3 < (int)param_4) {
    param_4 = param_4 + -0x168;
  }
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200(param_1,auStack_38);
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200(param_2,auStack_30);
  _GetDrawingOffset__9OffScreenFP5Point(param_2,&local_40);
  .glue::OffsetRect(auStack_30,local_3e,local_40);
  if (*(int *)(param_1 + 0xc) == 0) {
    .glue::HLock(*(undefined4 *)(param_1 + 0x16));
    uVar1 = _GetRowBytes__9OffScreenFv(param_1);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar2 = FUN_100a3200(param_1);
    _Copy__9OffScreenFPUcUsP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
              (uVar2,uVar1,*(undefined4 *)(param_2 + 0xc),param_3,auStack_38,auStack_30,0,param_4);
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x16));
  }
  else {
    _Copy__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
              (*(int *)(param_1 + 0xc),*(undefined4 *)(param_2 + 0xc),param_3,auStack_38,auStack_30,
               0,param_4,0);
  }
  return;
}


// ==== .CopyEveryScanLine16__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrs @ 10052970 ====

void .debug::_CopyEveryScanLine16__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrs
               (undefined8 param_1,undefined8 param_2,short param_3)

{
  uint *puVar1;
  undefined4 uVar2;
  ulonglong uVar3;
  int *piVar5;
  int *piVar6;
  ulonglong uVar4;
  short sVar7;
  short sVar8;
  ulonglong uVar9;
  undefined4 *puVar11;
  ulonglong uVar10;
  longlong lVar12;
  undefined4 *puVar14;
  longlong lVar13;
  uint uVar15;
  short local_38 [2];
  short local_34;
  undefined1 auStack_30 [48];
  
  .glue::GetPortBounds(param_1,local_38);
  piVar5 = (int *).glue::GetPortPixMap(param_1);
  piVar6 = (int *).glue::GetPortPixMap(param_2);
  puVar1 = (uint *)*piVar6;
  uVar3 = (ulonglong)*(short *)((uint *)*piVar5 + 1);
  uVar4 = (ulonglong)*(short *)(puVar1 + 1);
  uVar15 = (uint)((uVar4 & 0xffffffff) >> 4) & 0x3ff;
  if ((uVar3 & 0x3fff) < (uVar4 & 0x3fff)) {
    uVar15 = (uint)((uVar3 & 0x3fff) >> 4);
  }
  uVar4 = (uVar4 & 0x3fff) >> 4;
  uVar2 = *(undefined4 *)((int)puVar1 + 6);
  uVar9 = (ulonglong)*(uint *)*piVar5;
  lVar12 = (ulonglong)*puVar1 + uVar4 * 0x140 +
           ((longlong)(int)param_3 * (longlong)(int)uVar4 & 0xfffffffU) * 0x10;
  .glue::GetPortBounds(param_2,auStack_30);
  _MakeRectGlobal(auStack_30);
  _MyShieldCursor(auStack_30,uVar2);
  for (sVar8 = 0; (int)sVar8 < (int)((int)local_34 - (int)local_38[0] & 0xffffU); sVar8 = sVar8 + 1)
  {
    sVar7 = 0;
    if (uVar15 != 0) {
      uVar10 = uVar9;
      lVar13 = lVar12;
      if (8 < uVar15) {
        for (; (int)sVar7 < (int)(uVar15 - 8); sVar7 = sVar7 + 8) {
          puVar11 = (undefined4 *)uVar10;
          puVar14 = (undefined4 *)lVar13;
          *puVar14 = *puVar11;
          puVar14[1] = puVar11[1];
          puVar14[2] = puVar11[2];
          puVar14[3] = puVar11[3];
          puVar14[4] = puVar11[4];
          puVar14[5] = puVar11[5];
          puVar14[6] = puVar11[6];
          puVar14[7] = puVar11[7];
          puVar14[8] = puVar11[8];
          puVar14[9] = puVar11[9];
          puVar14[10] = puVar11[10];
          puVar14[0xb] = puVar11[0xb];
          puVar14[0xc] = puVar11[0xc];
          puVar14[0xd] = puVar11[0xd];
          puVar14[0xe] = puVar11[0xe];
          puVar14[0xf] = puVar11[0xf];
          puVar14[0x10] = puVar11[0x10];
          puVar14[0x11] = puVar11[0x11];
          puVar14[0x12] = puVar11[0x12];
          puVar14[0x13] = puVar11[0x13];
          puVar14[0x14] = puVar11[0x14];
          puVar14[0x15] = puVar11[0x15];
          puVar14[0x16] = puVar11[0x16];
          puVar14[0x17] = puVar11[0x17];
          puVar14[0x18] = puVar11[0x18];
          puVar14[0x19] = puVar11[0x19];
          puVar14[0x1a] = puVar11[0x1a];
          puVar14[0x1b] = puVar11[0x1b];
          puVar14[0x1c] = puVar11[0x1c];
          puVar14[0x1d] = puVar11[0x1d];
          puVar14[0x1e] = puVar11[0x1e];
          puVar14[0x1f] = puVar11[0x1f];
          uVar10 = uVar10 + 0x80;
          lVar13 = lVar13 + 0x80;
        }
      }
      for (; (int)sVar7 < (int)uVar15; sVar7 = sVar7 + 1) {
        puVar11 = (undefined4 *)uVar10;
        puVar14 = (undefined4 *)lVar13;
        *puVar14 = *puVar11;
        puVar14[1] = puVar11[1];
        puVar14[2] = puVar11[2];
        puVar14[3] = puVar11[3];
        uVar10 = uVar10 + 0x10;
        lVar13 = lVar13 + 0x10;
      }
    }
    uVar9 = uVar9 + (uVar3 & 0x3ff0);
    lVar12 = lVar12 + uVar4 * 0x10;
  }
  _MyUnShieldCursor();
  return;
}


// ==== .GetStaticArtSpec__9OffScreenFP6FSSpec @ 10052c70 ====

void .debug::_GetStaticArtSpec__9OffScreenFP6FSSpec(undefined2 *param_1)

{
  undefined8 uVar1;
  
  *param_1 = DAT_100b87b8;
  *(undefined4 *)(param_1 + 1) = DAT_100b87ba;
  uVar1 = DAT_100b87c6;
  *(undefined8 *)(param_1 + 3) = DAT_100b87be;
  *(undefined8 *)(param_1 + 7) = uVar1;
  uVar1 = DAT_100b87d6;
  *(undefined8 *)(param_1 + 0xb) = DAT_100b87ce;
  *(undefined8 *)(param_1 + 0xf) = uVar1;
  uVar1 = DAT_100b87e6;
  *(undefined8 *)(param_1 + 0x13) = DAT_100b87de;
  *(undefined8 *)(param_1 + 0x17) = uVar1;
  uVar1 = DAT_100b87f6;
  *(undefined8 *)(param_1 + 0x1b) = DAT_100b87ee;
  *(undefined8 *)(param_1 + 0x1f) = uVar1;
  return;
}


// ==== .MakeOffScreen__9OffScreenFP15OpaqueWindowPtrP4RectPvUs @ 10052d00 ====

undefined8 .debug::_MakeOffScreen__9OffScreenFP15OpaqueWindowPtrP4RectPvUs(void)

{
  _ErrorCodeAlert(0xffffffffffffffff,s__Old_Pre_GWorld_Code_Is_Actually_100b2184 + 0x73);
  return 0xffffffffffffffff;
}


// ==== .IOffScreen__9OffScreenFP4RectPvUs @ 10052d80 ====

void .debug::_IOffScreen__9OffScreenFP4RectPvUs
               (undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
  uVar1 = FUN_100a3200();
  FUN_100a3200(param_1,uVar1,param_2,param_3,param_4);
  return;
}


// ==== .SetPath__9OffScreenFPc @ 10052e40 ====

undefined8 .debug::_SetPath__9OffScreenFPc(undefined8 param_1)

{
  ulonglong uVar1;
  undefined8 uVar2;
  longlong lVar3;
  ulonglong uVar4;
  uint local_18c;
  undefined1 uStack_160;
  undefined1 uStack_15f;
  undefined2 local_15e;
  undefined4 local_15c;
  undefined2 local_158;
  undefined4 local_156;
  undefined1 auStack_152 [66];
  undefined1 auStack_110 [272];
  
  if (DAT_100b8800 != 0) {
    .glue::DisposePtr();
    DAT_100b8800 = 0;
  }
  uVar2 = .glue::HGetVol(auStack_110,&local_15e,&local_15c);
  if ((short)uVar2 == 0) {
    FUN_100a0700(auStack_110,param_1);
    _c2pstr(auStack_110);
    uVar2 = .glue::FSMakeFSSpec(local_15e,local_15c,auStack_110,&local_158);
    if ((short)uVar2 == 0) {
      uVar2 = .glue::ResolveAliasFile(&local_158,1,&uStack_160,&uStack_15f);
      uVar1 = (ulonglong)local_18c;
      if ((short)uVar2 == 0) {
        _absolutepathfromfilespec(&local_158,auStack_110);
        FUN_100a0770(auStack_110,uVar1 - 0x303c);
      }
    }
  }
  if ((short)uVar2 == 0) {
    lVar3 = FUN_100a06e0(auStack_110);
    uVar4 = .glue::NewPtr(lVar3 + 1);
    uVar1 = (ulonglong)local_18c;
    DAT_100b8800 = (int)uVar4;
    if ((uVar4 & 0xffffffff) == 0) {
      .glue::MemError();
      uVar1 = (ulonglong)local_18c;
    }
    else {
      FUN_100a0700(uVar4,auStack_110);
    }
    _PL_strcpy(auStack_110,&DAT_100b232e);
    _PL_strcat(auStack_110,auStack_152);
    _PL_strcat(auStack_110,&DAT_100b2330);
    uVar2 = .glue::FSMakeFSSpec(local_158,local_156,auStack_110,uVar1 + 0x6434);
  }
  return uVar2;
}


// ==== .FindImageRect__9OffScreenFP4RectP4Rect @ 10053010 ====

void .debug::_FindImageRect__9OffScreenFP4RectP4Rect
               (undefined8 param_1,short *param_2,short *param_3)

{
  *param_3 = *param_2;
  param_3[1] = param_2[1];
  param_3[2] = param_2[2];
  param_3[3] = param_2[3];
  .glue::OffsetRect(param_3,-param_2[1],-*param_2);
  return;
}


// ==== .ComputeMinimumTrimRect__9OffScreenFv @ 100530b0 ====

void .debug::_ComputeMinimumTrimRect__9OffScreenFv(int param_1)

{
  *(short *)(param_1 + 0x6a) = *(short *)(param_1 + 0x62);
  *(short *)(param_1 + 0x6c) = *(short *)(param_1 + 100);
  *(short *)(param_1 + 0x6e) = *(short *)(param_1 + 0x66);
  *(short *)(param_1 + 0x70) = *(short *)(param_1 + 0x68);
  *(short *)(param_1 + 0x60) =
       (short)(((int)*(short *)(param_1 + 0x68) - (int)*(short *)(param_1 + 100)) / 2) -
       (short)(((int)*(short *)(param_1 + 0x68) - (int)*(short *)(param_1 + 100)) / 2);
  *(short *)(param_1 + 0x5e) =
       (short)(((int)*(short *)(param_1 + 0x66) - (int)*(short *)(param_1 + 0x62)) / 2) -
       (short)(((int)*(short *)(param_1 + 0x66) - (int)*(short *)(param_1 + 0x62)) / 2);
  return;
}


// ==== .GetDrawingOffset__9OffScreenFP5Point @ 10053170 ====

void .debug::_GetDrawingOffset__9OffScreenFP5Point(int param_1,undefined2 *param_2)

{
  *param_2 = *(undefined2 *)(param_1 + 0x5e);
  param_2[1] = *(undefined2 *)(param_1 + 0x60);
  return;
}


// ==== .OpenImageFile__9OffScreenFPc @ 100531c0 ====

undefined8 .debug::_OpenImageFile__9OffScreenFPc(int param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  short sVar2;
  undefined8 uVar3;
  int local_4c;
  
  ppuVar1 = &_toc;
  uVar3 = 0;
  _BumpCursor();
  if (*(short *)(param_1 + 0x86) == -1) {
    FUN_100a0700(param_1 + 0x1c,param_2);
    if (ppuVar1[0x18f9] == (undefined *)0x0) {
      .glue::DebugStr(&DAT_100b2350);
    }
    FUN_100a0700(&DAT_100b87be,param_2);
    _c2pstr(&DAT_100b87be);
    sVar2 = .glue::FSpOpenResFile(&DAT_100b87b8,1);
    *(short *)(param_1 + 0x86) = sVar2;
    if (sVar2 == -1) {
      if (*(int *)(local_4c + 0x6430) == 0) {
        .glue::DebugStr(&DAT_100b2350);
      }
      FUN_100a0700(&DAT_100b880a,param_2);
      _c2pstr(&DAT_100b880a);
      sVar2 = .glue::FSpOpenResFile(&DAT_100b8804,1);
      *(short *)(param_1 + 0x86) = sVar2;
      if (sVar2 == -1) {
        uVar3 = 0xffffffffffffffff;
      }
      else {
        *(undefined2 *)(param_1 + 0x88) = 1;
      }
    }
  }
  else {
    *(short *)(param_1 + 0x88) = *(short *)(param_1 + 0x88) + 1;
  }
  return uVar3;
}


// ==== .CloseImageFile__9OffScreenFv @ 10053330 ====

undefined8 .debug::_CloseImageFile__9OffScreenFv(int param_1)

{
  short sVar1;
  
  sVar1 = *(short *)(param_1 + 0x88) + -1;
  *(short *)(param_1 + 0x88) = sVar1;
  if (sVar1 < 1) {
    .glue::CloseResFile(*(undefined2 *)(param_1 + 0x86));
    *(undefined2 *)(param_1 + 0x86) = 0xffff;
  }
  return 0;
}


// ==== .GetPixelValue__9OffScreenFsss @ 100533c0 ====

undefined1
.debug::_GetPixelValue__9OffScreenFsss
          (undefined8 param_1,short param_2,short param_3,undefined8 param_4)

{
  uint uVar1;
  int iVar2;
  short local_20 [16];
  
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(param_1,param_4,local_20);
  uVar1 = _GetRowBytes__9OffScreenFv(param_1);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
  iVar2 = FUN_100a3200(param_1);
  return *(undefined1 *)
          (iVar2 + ((int)param_3 + (int)local_20[0]) * (uVar1 & 0xffff) + (int)param_2);
}


// ==== .GetGrafPort__9OffScreenFv @ 10053490 ====

undefined4 .debug::_GetGrafPort__9OffScreenFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0xc);
}


// ==== .DisposePorts__9OffScreenFv @ 100534d0 ====

void .debug::_DisposePorts__9OffScreenFv(void)

{
  if (DAT_100b884c != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(DAT_100b884c,PTR_PTR_100aa8e0,0);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200();
  }
  return;
}


// ==== .GetRowBytes__9OffScreenFv @ 10053560 ====

ushort .debug::_GetRowBytes__9OffScreenFv(int param_1)

{
  int *piVar1;
  ushort uVar2;
  
  uVar2 = 0;
  if (*(int *)(param_1 + 0xc) == 0) {
    uVar2 = *(ushort *)(param_1 + 0x1a);
  }
  else {
    piVar1 = (int *).glue::GetPortPixMap(*(int *)(param_1 + 0xc));
    if (piVar1 != (int *)0x0) {
      uVar2 = *(ushort *)(*piVar1 + 4) & 0x3fff;
    }
  }
  return uVar2;
}


// ==== .GetBaseAddr__9OffScreenFv @ 100535f0 ====

undefined4 .debug::_GetBaseAddr__9OffScreenFv(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if (*(int *)(param_1 + 0xc) == 0) {
    if (*(undefined4 **)(param_1 + 0x16) != (undefined4 *)0x0) {
      uVar2 = **(undefined4 **)(param_1 + 0x16);
    }
  }
  else {
    puVar1 = (undefined4 *).glue::GetPortPixMap(*(int *)(param_1 + 0xc));
    if (puVar1 != (undefined4 *)0x0) {
      uVar2 = *(undefined4 *)*puVar1;
    }
  }
  return uVar2;
}


// ==== .DrawGroundTilesPD__9OffScreenFP5RwV3dfP7TileMapP9OffScreensPUl @ 10053690 ====

void .debug::_DrawGroundTilesPD__9OffScreenFP5RwV3dfP7TileMapP9OffScreensPUl
               (undefined8 param_1,float *param_2,undefined8 param_3,ulonglong param_4,
               ulonglong param_5,short param_6,undefined8 param_7)

{
  float fVar1;
  float fVar2;
  char cVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  float *pfVar7;
  float fVar8;
  float fVar9;
  int iVar10;
  float fVar11;
  float fVar12;
  short *psVar13;
  int iVar18;
  int iVar19;
  int *piVar20;
  uint uVar21;
  int iVar22;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined1 uVar24;
  uint uVar23;
  short sVar25;
  short *psVar26;
  short *psVar27;
  short *psVar28;
  short *psVar29;
  short *psVar30;
  short *psVar31;
  int unaff_r16;
  byte *pbVar32;
  uint unaff_r17;
  byte *pbVar33;
  int unaff_r18;
  byte *pbVar34;
  ulonglong uVar35;
  uint uVar36;
  longlong lVar37;
  float *pfVar38;
  int iVar39;
  int iVar40;
  uint unaff_r28;
  ushort uVar41;
  int unaff_r29;
  ulonglong uVar42;
  uint uVar43;
  double dVar44;
  undefined8 extraout_f1;
  double dVar45;
  double dVar46;
  undefined8 uVar47;
  undefined8 uVar48;
  double dVar49;
  double dVar50;
  double dVar51;
  double dVar52;
  double dVar53;
  double dVar54;
  int local_cc;
  undefined8 local_a0;
  
  uVar35 = ZEXT48(&_toc);
  iVar18 = FUN_1009c60c();
  lVar37 = uVar35 + 0x63d0;
  iVar10 = (int)uVar35;
  pfVar38 = (float *)(iVar10 + 0x5390);
  pfVar7 = *(float **)(iVar10 + -0x71c0);
  uVar14 = extraout_f1;
  iVar19 = _GetCurrentKeyboardSnapShot();
  iVar40 = (int)param_7;
  if ((*(byte *)(iVar19 + 7) >> 3 & 1) == 0) {
    if (*(char *)(iVar19 + 6) < '\0') {
      uVar47 = _FastSinDegrees(uVar14);
      uVar48 = _FastCosDegrees(uVar14);
      uVar14 = .glue::X2Fix(uVar47);
      uVar47 = .glue::X2Fix(uVar48);
      uVar48 = .glue::X2Fix((double)*param_2);
      uVar15 = .glue::X2Fix((double)param_2[1]);
      uVar16 = .glue::X2Fix((double)param_2[2]);
      uVar17 = .glue::GetPortPixMap(*(undefined4 *)(iVar18 + 0xc));
      uVar24 = .glue::HGetState();
      FUN_10098bdc(*(undefined4 *)(iVar18 + 0xc),uVar48,uVar15,uVar16,uVar14,uVar47,param_4,param_7)
      ;
      .glue::HSetState(uVar17,uVar24);
    }
    else {
      uVar47 = _FastSinDegrees(uVar14);
      uVar48 = _FastCosDegrees(uVar14);
      uVar14 = .glue::X2Fix(uVar47);
      uVar47 = .glue::X2Fix(uVar48);
      uVar48 = .glue::X2Fix((double)*param_2);
      uVar15 = .glue::X2Fix((double)param_2[1]);
      uVar16 = .glue::X2Fix((double)param_2[2]);
      if ((param_5 & 0xffffffff) != 0) {
        piVar20 = (int *).glue::GetPortPixMap(*(undefined4 *)((int)param_5 + 0xc));
        uVar23 = _GetRowBytes__9OffScreenFv(param_5);
        unaff_r17 = uVar23 & 0xffff;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
        iVar19 = FUN_100a3200(param_5);
        unaff_r16 = iVar19 + (((int)*(short *)(*piVar20 + 10) - (int)*(short *)(*piVar20 + 6)) + 1)
                             * unaff_r17 + (int)param_6;
      }
      *(int *)(iVar10 + 0x63d8) = iVar40;
      *(int *)lVar37 = unaff_r16;
      *(uint *)(iVar10 + 0x63d4) = unaff_r17;
      uVar17 = .glue::GetPortPixMap(*(undefined4 *)(iVar18 + 0xc));
      uVar24 = .glue::HGetState();
      FUN_10099778(*(undefined4 *)(iVar18 + 0xc),uVar48,uVar15,uVar16,uVar14,uVar47,param_4,lVar37);
      .glue::HSetState(uVar17,uVar24);
    }
  }
  else if (((param_4 & 0xffffffff) != 0) && (*pfVar7 < param_2[1])) {
    dVar50 = (double)((*param_2 / pfVar7[1]) * *(float *)((int)uVar35 + 0x5394));
    dVar51 = (double)((param_2[2] / pfVar7[1]) * -*pfVar38);
    dVar45 = (double)_FastCosDegrees(uVar14);
    dVar46 = (double)_FastSinDegrees(uVar14);
    psVar13 = (short *)param_4;
    dVar53 = (double)(float)(dVar45 / (double)pfVar7[1]);
    sVar4 = *psVar13;
    sVar5 = psVar13[1];
    dVar52 = (double)(float)(dVar46 / (double)pfVar7[1]);
    sVar25 = (short)(1 << ((int)sVar4 & 0x3fU)) + -1;
    dVar45 = (double)(float)((double)pfVar7[2] * dVar53);
    uVar35 = (ulonglong)sVar25;
    dVar54 = (double)(float)((double)pfVar7[2] * dVar52);
    dVar46 = (double)((-param_2[1] * *pfVar38 * *(float *)(iVar10 + 0x5388)) /
                     *(float *)(iVar10 + 0x538c));
    uVar43 = (uint)(short)((short)(1 << ((int)sVar5 & 0x3fU)) + -1);
    piVar20 = (int *).glue::GetPortPixMap(*(undefined4 *)(iVar18 + 0xc));
    sVar6 = *(short *)(*piVar20 + 4);
    uVar23 = (int)sVar6 & 0x3fff;
    iVar19 = FUN_100a3200(iVar18);
    iVar18 = *piVar20;
    iVar39 = (int)*(short *)(iVar18 + 0xc) - (int)*(short *)(iVar18 + 8);
    iVar18 = (int)*(short *)(iVar18 + 10) - (int)*(short *)(iVar18 + 6);
    if ((param_5 & 0xffffffff) != 0) {
      piVar20 = (int *).glue::GetPortPixMap(*(undefined4 *)((int)param_5 + 0xc));
      uVar21 = _GetRowBytes__9OffScreenFv(param_5);
      unaff_r28 = uVar21 & 0xffff;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      iVar22 = FUN_100a3200(param_5);
      unaff_r29 = iVar22 + param_6;
      unaff_r18 = (int)*(short *)(*piVar20 + 10) - (int)*(short *)(*piVar20 + 6);
    }
    iVar22 = iVar39 / 2;
    psVar29 = (short *)(iVar19 + iVar18 * uVar23 + iVar22);
    pbVar34 = (byte *)(iVar22 + unaff_r29 + (unaff_r18 + 1) * unaff_r28);
    psVar26 = (short *)((int)psVar29 + uVar23);
    uVar23 = (int)sVar6 & 0x3fff;
    iVar19 = iVar22 - (iVar39 - (iVar39 >> 0x1f) >> 0x1f) >> 1;
    iVar39 = iVar18 + 1;
    while (iVar18 / 2 < iVar39) {
      iVar39 = iVar39 + -2;
      psVar29 = psVar29 + -uVar23;
      local_a0 = (double)CONCAT44(0x43300000,iVar39 - (iVar18 / 2 + -3) ^ 0x80000000);
      psVar26 = psVar26 + -uVar23;
      pbVar34 = pbVar34 + (unaff_r28 & 0x7fffffff) * -2;
      fVar2 = (float)(dVar46 / (double)(float)(local_a0 - **(double **)(local_cc + -0x71c4)));
      dVar49 = (double)(fVar2 * -*pfVar38);
      dVar44 = (double)((fVar2 * *(float *)(iVar10 + 0x538c)) / *(float *)(iVar10 + 0x5388));
      fVar2 = (float)((double)(float)(dVar49 * dVar52) + dVar50);
      fVar1 = (float)((double)(float)(dVar49 * dVar53) + dVar51);
      fVar11 = -(float)(dVar44 * -dVar45);
      fVar8 = -(float)(dVar44 * dVar54);
      lVar37 = (longlong)iVar19;
      fVar9 = fVar1;
      fVar12 = fVar2;
      psVar27 = psVar26;
      psVar28 = psVar26;
      psVar30 = psVar29;
      psVar31 = psVar29;
      pbVar32 = pbVar34;
      pbVar33 = pbVar34;
      if (0 < iVar19) {
        do {
          uVar21 = (uint)fVar2;
          uVar42 = (ulonglong)(uint)(int)fVar1;
          uVar36 = (uint)sVar4;
          piVar20 = (int *)(psVar13 +
                           (((uVar43 & (int)fVar1 >> ((int)sVar4 & 0x3fU)) << ((int)sVar5 & 0x3fU))
                           + (uVar43 & (int)uVar21 >> (uVar36 & 0x3f))) * 4 + 3);
          cVar3 = *(char *)(piVar20 + 1);
          if (cVar3 == '\x02') {
            uVar41 = (ushort)*(byte *)((uVar21 & (int)sVar25) +
                                      *piVar20 +
                                      *(int *)(iVar40 + (int)((uVar35 - (uVar35 & uVar42) &
                                                              0xffffffff) << 2)));
          }
          else if (cVar3 < '\x02') {
            if (cVar3 == '\0') {
              uVar41 = (ushort)*(byte *)((uVar21 & (int)sVar25) +
                                        *piVar20 + *(int *)(iVar40 + (int)((uVar42 & uVar35) << 2)))
              ;
            }
            else {
              if (cVar3 < '\0') goto LAB_10053a44;
              uVar41 = (ushort)*(byte *)(((int)sVar25 - ((int)sVar25 & uVar21)) +
                                        *piVar20 + *(int *)(iVar40 + (int)((uVar42 & uVar35) << 2)))
              ;
            }
          }
          else if (cVar3 < '\x04') {
            uVar41 = (ushort)*(byte *)(((int)sVar25 - ((int)sVar25 & uVar21)) +
                                      *piVar20 +
                                      *(int *)(iVar40 + (int)((uVar35 - (uVar35 & uVar42) &
                                                              0xffffffff) << 2)));
          }
          else {
LAB_10053a44:
            uVar41 = (ushort)*pbVar32;
          }
          fVar9 = fVar9 - fVar8;
          fVar12 = fVar12 - fVar11;
          *psVar30 = uVar41 * 0x101;
          *psVar27 = uVar41 * 0x101;
          uVar21 = (uint)fVar12;
          psVar30 = psVar30 + 1;
          fVar2 = fVar2 + fVar11;
          fVar1 = fVar1 + fVar8;
          psVar27 = psVar27 + 1;
          pbVar32 = pbVar32 + 2;
          uVar42 = (ulonglong)(uint)(int)fVar9;
          pbVar33 = pbVar33 + -2;
          piVar20 = (int *)(psVar13 +
                           (((uVar43 & (int)fVar9 >> (uVar36 & 0x3f)) << ((int)sVar5 & 0x3fU)) +
                           (uVar43 & (int)uVar21 >> (uVar36 & 0x3f))) * 4 + 3);
          cVar3 = *(char *)(piVar20 + 1);
          if (cVar3 == '\x02') {
            uVar41 = (ushort)*(byte *)((uVar21 & (int)sVar25) +
                                      *piVar20 +
                                      *(int *)(iVar40 + (int)((uVar35 - (uVar35 & uVar42) &
                                                              0xffffffff) << 2)));
          }
          else if (cVar3 < '\x02') {
            if (cVar3 == '\0') {
              uVar41 = (ushort)*(byte *)((uVar21 & (int)sVar25) +
                                        *piVar20 + *(int *)(iVar40 + (int)((uVar42 & uVar35) << 2)))
              ;
            }
            else {
              if (cVar3 < '\0') goto LAB_10053b70;
              uVar41 = (ushort)*(byte *)(((int)sVar25 - ((int)sVar25 & uVar21)) +
                                        *piVar20 + *(int *)(iVar40 + (int)((uVar42 & uVar35) << 2)))
              ;
            }
          }
          else if (cVar3 < '\x04') {
            uVar41 = (ushort)*(byte *)(((int)sVar25 - ((int)sVar25 & uVar21)) +
                                      *piVar20 +
                                      *(int *)(iVar40 + (int)((uVar35 - (uVar35 & uVar42) &
                                                              0xffffffff) << 2)));
          }
          else {
LAB_10053b70:
            uVar41 = (ushort)*pbVar33;
          }
          psVar31 = psVar31 + -1;
          *psVar31 = uVar41 * 0x101;
          psVar28 = psVar28 + -1;
          *psVar28 = uVar41 * 0x101;
          lVar37 = lVar37 + -1;
        } while (lVar37 != 0);
      }
    }
  }
  FUN_1009c65c();
  return;
}


// ==== .OpenResourceFile__9OffScreenFPc @ 10053e20 ====

void .debug::_OpenResourceFile__9OffScreenFPc(undefined8 param_1)

{
  short sVar1;
  int local_4c;
  
  if (DAT_100b87b4 == 0) {
    .glue::DebugStr(&DAT_100b2350);
  }
  FUN_100a0700(&DAT_100b87be,param_1);
  _c2pstr(&DAT_100b87be);
  sVar1 = .glue::FSpOpenResFile(&DAT_100b87b8,1);
  if (sVar1 == -1) {
    if (*(int *)(local_4c + 0x6430) == 0) {
      .glue::DebugStr(&DAT_100b2350);
    }
    FUN_100a0700(&DAT_100b880a,param_1);
    _c2pstr(&DAT_100b880a);
    .glue::FSpOpenResFile(&DAT_100b8804,1);
  }
  return;
}


// ==== .GetImageFileName__9OffScreenFv @ 10053f30 ====

longlong .debug::_GetImageFileName__9OffScreenFv(longlong param_1)

{
  return param_1 + 0x1c;
}


// ==== .CopyTo__9OffScreenFP9OffScreensP4RectP4Rect @ 10053f70 ====

void .debug::_CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
               (int param_1,int param_2,undefined8 param_3)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined1 local_20 [8];
  undefined1 local_18 [24];
  
  if (*(int *)(param_1 + 0xc) == 0) {
    .glue::HLock(*(undefined4 *)(param_1 + 0x16));
    uVar1 = _GetRowBytes__9OffScreenFv(param_1);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar2 = FUN_100a3200(param_1);
    _Copy__9OffScreenFPUcUsP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
              (uVar2,uVar1,*(undefined4 *)(param_2 + 0xc),param_3,local_20,local_18,0,0);
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x16));
  }
  else {
    _Copy__9OffScreenFP13OpaqueGrafPtrP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandle
              (*(int *)(param_1 + 0xc),*(undefined4 *)(param_2 + 0xc),param_3,local_20,local_18,0);
  }
  return;
}


// ==== .DrawGroundTiles__9OffScreenFP5RwV3dfP7TileMapP9OffScreensPUl @ 100540c0 ====

void .debug::_DrawGroundTiles__9OffScreenFP5RwV3dfP7TileMapP9OffScreensPUl
               (undefined8 param_1,int param_2,float *param_3,undefined8 param_4,undefined8 param_5,
               int param_6,short param_7,undefined8 param_8)

{
  short sVar1;
  short sVar2;
  int iVar7;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  int *piVar8;
  uint uVar9;
  undefined8 uVar6;
  undefined1 uVar11;
  undefined2 uVar10;
  int iVar12;
  int unaff_r21;
  uint unaff_r22;
  undefined8 uVar13;
  undefined8 uVar14;
  
  iVar7 = _GetCurrentKeyboardSnapShot();
  if ((*(byte *)(iVar7 + 7) >> 3 & 1) == 0) {
    uVar13 = _FastSinDegrees(param_1);
    uVar14 = _FastCosDegrees(param_1);
    uVar13 = .glue::X2Fix(uVar13);
    uVar14 = .glue::X2Fix(uVar14);
    uVar3 = .glue::X2Fix((double)*param_3);
    uVar4 = .glue::X2Fix((double)param_3[1]);
    uVar5 = .glue::X2Fix((double)param_3[2]);
    if (param_6 != 0) {
      piVar8 = (int *).glue::GetPortPixMap(*(undefined4 *)(param_6 + 0xc));
      uVar9 = _GetRowBytes__9OffScreenFv(param_6);
      unaff_r22 = uVar9 & 0xffff;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      iVar7 = FUN_100a3200(param_6);
      unaff_r21 = iVar7 + (((int)*(short *)(*piVar8 + 10) - (int)*(short *)(*piVar8 + 6)) + 1) *
                          unaff_r22 + (int)param_7;
    }
    DAT_100b87a8 = (undefined4)param_8;
    DAT_100b87a0 = unaff_r21;
    DAT_100b87a4 = unaff_r22;
    uVar6 = .glue::GetPortPixMap(*(undefined4 *)(param_2 + 0xc));
    uVar11 = .glue::HGetState();
    _DrawGroundTilesPPC5
              (*(undefined4 *)(param_2 + 0xc),uVar3,uVar4,uVar5,uVar13,uVar14,param_5,&DAT_100b87a0)
    ;
    .glue::HSetState(uVar6,uVar11);
  }
  else {
    piVar8 = (int *).glue::GetPortPixMap(*(undefined4 *)(param_2 + 0xc));
    uVar10 = _GetRowBytes__9OffScreenFv(param_2);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar13 = FUN_100a3200(param_2);
    iVar7 = *piVar8;
    iVar12 = (int)*(short *)(iVar7 + 0xc);
    sVar1 = *(short *)(iVar7 + 6);
    sVar2 = *(short *)(iVar7 + 10);
    iVar7 = iVar12 - *(short *)(iVar7 + 8);
    if (param_6 != 0) {
      piVar8 = (int *).glue::GetPortPixMap(*(undefined4 *)(param_6 + 0xc));
      _GetRowBytes__9OffScreenFv(param_6);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      FUN_100a3200(param_6);
      iVar12 = *piVar8;
    }
    _DrawGroundTilesC2(param_1,param_3,iVar12,param_5,param_8,uVar13,uVar10,iVar7,
                       (longlong)sVar2 - (longlong)sVar1);
  }
  return;
}


// ==== .DuplicateToWindow__9OffScreenFP13OpaqueGrafPtrP4Rect @ 10054390 ====

void .debug::_DuplicateToWindow__9OffScreenFP13OpaqueGrafPtrP4Rect
               (int param_1,undefined8 param_2,short *param_3)

{
  short sVar1;
  short sVar2;
  int iVar3;
  undefined2 uVar6;
  undefined8 uVar4;
  undefined8 uVar5;
  ulonglong uVar7;
  int local_6c;
  int local_40;
  int local_3c;
  undefined4 local_38 [2];
  undefined1 local_30 [48];
  
  uVar6 = _GetRowBytes__9OffScreenFv();
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
  uVar4 = FUN_100a3200(param_1);
  uVar5 = .glue::GetWindowFromPort(param_2);
  _WindowToDevice(uVar5,&local_3c,&local_40);
  iVar3 = local_3c + param_3[1] * 2 + *param_3 * local_40;
  sVar1 = *param_3;
  sVar2 = param_3[2];
  uVar7 = (longlong)param_3[3] - (longlong)param_3[1];
  if (*(short *)(param_1 + 0x14) == 0x10) {
    uVar7 = (uVar7 & 0x7fffffff) << 1;
  }
  else if (*(short *)(param_1 + 0x14) == 0x20) {
    uVar7 = (uVar7 & 0x3fffffff) << 2;
  }
  .glue::SetPt(local_38,0,0);
  _MakeRectGlobal(local_30);
  _MyShieldCursor(local_30,local_38[0]);
  if (*(char *)(local_6c + 0x63cc) == '\0') {
    _PixMapCopy8to16(uVar6,uVar4,uVar7,(longlong)sVar2 - (longlong)sVar1,local_40,iVar3);
  }
  else {
    _PixMapCopyEven4__FiPUciiiPUc
              (uVar6,uVar4,uVar7,(longlong)sVar2 - (longlong)sVar1,local_40,iVar3);
  }
  _MyUnShieldCursor();
  return;
}


// ==== .GetOffset__9OffScreenFPsPs @ 10054550 ====

void .debug::_GetOffset__9OffScreenFPsPs(undefined8 param_1,undefined2 *param_2,undefined2 *param_3)

{
  *param_2 = 0;
  *param_3 = 0;
  return;
}


// ==== .DuplicateToWindowHFlip__9OffScreenFP13OpaqueGrafPtrP4Rect @ 10054590 ====

void .debug::_DuplicateToWindowHFlip__9OffScreenFP13OpaqueGrafPtrP4Rect
               (undefined8 param_1,undefined8 param_2,short *param_3)

{
  short sVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  undefined2 uVar7;
  undefined8 uVar5;
  int *piVar6;
  longlong lVar8;
  longlong lVar9;
  undefined4 local_30 [2];
  undefined1 local_28 [40];
  
  uVar7 = _GetRowBytes__9OffScreenFv();
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
  uVar5 = FUN_100a3200(param_1);
  piVar6 = (int *).glue::GetPortPixMap(param_2);
  sVar1 = *param_3;
  uVar4 = (int)*(short *)((uint *)*piVar6 + 1) & 0x3fff;
  sVar2 = param_3[1];
  uVar3 = *(uint *)*piVar6;
  lVar8 = (longlong)param_3[3] - (longlong)sVar2;
  lVar9 = (longlong)param_3[2] - (longlong)sVar1;
  .glue::SetPt(local_30,0,0);
  _MakeRectGlobal(local_28);
  _MyShieldCursor(local_28,local_30[0]);
  FUN_100a3200(lVar8,lVar9,uVar7,uVar5,lVar8,lVar9,uVar4,
               (ulonglong)uVar3 + (longlong)sVar2 + (longlong)(int)sVar1 * (longlong)(int)uVar4);
  _MyUnShieldCursor();
  return;
}


// ==== .SetPath__9OffScreenFPcPc @ 10054700 ====

undefined8 .debug::_SetPath__9OffScreenFPcPc(undefined8 param_1,undefined8 param_2)

{
  ulonglong uVar1;
  undefined8 uVar2;
  longlong lVar3;
  ulonglong uVar4;
  uint local_18c;
  undefined1 uStack_160;
  undefined1 uStack_15f;
  undefined2 local_15e;
  undefined4 local_15c;
  undefined2 local_158;
  undefined4 local_156;
  undefined1 auStack_152 [66];
  undefined1 auStack_110 [272];
  
  _SetPath__9OffScreenFPc();
  if (DAT_100b87b4 != 0) {
    .glue::DisposePtr();
    DAT_100b87b4 = 0;
  }
  uVar2 = .glue::HGetVol(auStack_110,&local_15e,&local_15c);
  if ((short)uVar2 == 0) {
    FUN_100a0700(auStack_110,param_2);
    _c2pstr(auStack_110);
    uVar2 = .glue::FSMakeFSSpec(local_15e,local_15c,auStack_110,&local_158);
    if ((short)uVar2 == 0) {
      uVar2 = .glue::ResolveAliasFile(&local_158,1,&uStack_160,&uStack_15f);
      uVar1 = (ulonglong)local_18c;
      if ((short)uVar2 == 0) {
        _absolutepathfromfilespec(&local_158,auStack_110);
        FUN_100a0770(auStack_110,uVar1 - 0x303c);
      }
    }
  }
  if ((short)uVar2 == 0) {
    lVar3 = FUN_100a06e0(auStack_110);
    uVar4 = .glue::NewPtr(lVar3 + 1);
    uVar1 = (ulonglong)local_18c;
    DAT_100b87b4 = (int)uVar4;
    if ((uVar4 & 0xffffffff) == 0) {
      .glue::MemError();
      uVar1 = (ulonglong)local_18c;
    }
    else {
      FUN_100a0700(uVar4,auStack_110);
    }
    _PL_strcpy(auStack_110,&DAT_100b232e);
    _PL_strcat(auStack_110,auStack_152);
    _PL_strcat(auStack_110,&DAT_100b2330);
    uVar2 = .glue::FSMakeFSSpec(local_158,local_156,auStack_110,uVar1 + 0x63e8);
  }
  return uVar2;
}


// ==== .SavePort__9OffScreenFv @ 100548d0 ====

void .debug::_SavePort__9OffScreenFv(void)

{
  .glue::GetPort(&DAT_100b87ac);
  return;
}


// ==== .RestorePort__9OffScreenFv @ 10054930 ====

void .debug::_RestorePort__9OffScreenFv(void)

{
  .glue::SetPort(DAT_100b87ac);
  return;
}


// ==== .Copy__9OffScreenFPUcUsP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr @ 10054990 ====

void .debug::_Copy__9OffScreenFPUcUsP13OpaqueGrafPtrsP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
               (longlong param_1,uint param_2,undefined8 param_3,short param_4,short *param_5,
               short *param_6,undefined8 param_7,short param_8)

{
  bool bVar1;
  bool bVar2;
  short sVar3;
  uint uVar4;
  short sVar5;
  int *piVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  int iVar10;
  longlong lVar11;
  longlong lVar12;
  undefined4 in_stack_00000038;
  uint local_7c;
  short local_48;
  short local_46;
  short local_44;
  short local_42;
  
  param_2 = param_2 & 0xffff;
  if (param_6[3] == param_6[1]) {
    return;
  }
  if (param_6[2] == *param_6) {
    return;
  }
  .glue::GetPortBounds(param_3,&local_48);
  sVar3 = param_6[3];
  bVar1 = sVar3 < param_6[1];
  if (bVar1) {
    param_6[3] = param_6[1];
    param_6[1] = sVar3;
  }
  sVar3 = param_6[2];
  bVar2 = sVar3 < *param_6;
  if (bVar2) {
    param_6[2] = *param_6;
    *param_6 = sVar3;
  }
  sVar3 = param_6[1];
  if (sVar3 < (short)(local_46 + param_8)) {
    sVar5 = (local_46 + param_8) - sVar3;
    if (bVar1) {
      param_5[3] = param_5[3] -
                   (short)(((int)sVar5 * ((int)param_5[3] - (int)param_5[1])) /
                          ((int)param_6[3] - (int)sVar3));
    }
    else {
      param_5[1] = param_5[1] +
                   (short)(((int)sVar5 * ((int)param_5[3] - (int)param_5[1])) /
                          ((int)param_6[3] - (int)sVar3));
    }
    param_6[1] = param_6[1] + sVar5;
  }
  sVar3 = param_6[3];
  if ((short)(local_42 + param_8) < sVar3) {
    sVar5 = sVar3 - (local_42 + param_8);
    if (bVar1) {
      param_5[1] = param_5[1] +
                   (short)(((int)sVar5 * ((int)param_5[3] - (int)param_5[1])) /
                          ((int)sVar3 - (int)param_6[1]));
    }
    else {
      param_5[3] = param_5[3] -
                   (short)(((int)sVar5 * ((int)param_5[3] - (int)param_5[1])) /
                          ((int)sVar3 - (int)param_6[1]));
    }
    param_6[3] = param_6[3] - sVar5;
  }
  sVar3 = *param_6;
  if (sVar3 < local_48) {
    sVar5 = local_48 - sVar3;
    if (bVar2) {
      param_5[2] = param_5[2] -
                   (short)(((int)sVar5 * ((int)param_5[2] - (int)*param_5)) /
                          ((int)param_6[2] - (int)sVar3));
    }
    else {
      *param_5 = *param_5 +
                 (short)(((int)sVar5 * ((int)param_5[2] - (int)*param_5)) /
                        ((int)param_6[2] - (int)sVar3));
    }
    *param_6 = *param_6 + sVar5;
  }
  sVar3 = param_6[2];
  if (local_44 < sVar3) {
    sVar5 = sVar3 - local_44;
    if (bVar2) {
      *param_5 = *param_5 +
                 (short)(((int)sVar5 * ((int)param_5[2] - (int)*param_5)) /
                        ((int)sVar3 - (int)*param_6));
    }
    else {
      param_5[2] = param_5[2] -
                   (short)(((int)sVar5 * ((int)param_5[2] - (int)*param_5)) /
                          ((int)sVar3 - (int)*param_6));
    }
    param_6[2] = param_6[2] - sVar5;
  }
  piVar6 = (int *).glue::GetPortPixMap(param_3);
  uVar4 = (int)*(short *)((uint *)*piVar6 + 1) & 0x3fff;
  lVar8 = (longlong)param_5[3] - (longlong)param_5[1];
  param_1 = param_1 + (longlong)param_5[1] + (longlong)(int)*param_5 * (longlong)(int)param_2;
  lVar7 = (ulonglong)*(uint *)*piVar6 +
          (longlong)param_6[1] + (longlong)(int)*param_6 * (longlong)(int)uVar4;
  lVar9 = (longlong)param_6[3] - (longlong)param_6[1];
  lVar11 = (longlong)param_5[2] - (longlong)*param_5;
  lVar12 = (longlong)param_6[2] - (longlong)*param_6;
  if (lVar8 < 1) {
    return;
  }
  iVar10 = (int)lVar9;
  if (iVar10 < 1) {
    return;
  }
  if ((int)lVar11 < 1) {
    return;
  }
  if ((int)lVar12 < 1) {
    return;
  }
  if (param_4 != 0x424) {
    if (param_4 < 0x424) {
      if (param_4 == 0x100) {
        _PixMapSkew__FiiiPUciiiPUcl(lVar8,lVar11,param_2,param_1,lVar9,lVar12,uVar4,lVar7);
        return;
      }
      if (param_4 < 0x100) {
        if (param_4 == 0x24) {
          if (bVar1) {
            _ScalePixMapTransparentHFlip__FiiiPUciiiPUc
                      (lVar8,lVar11,param_2,param_1,lVar9,lVar12,uVar4,lVar7);
            return;
          }
          if (iVar10 < 4) {
            _ScalePixMapTransparent__FiiiPUciiiPUc
                      (lVar8,lVar11,param_2,param_1,lVar9,lVar12,uVar4,lVar7);
            return;
          }
          FUN_100a3200(lVar8,lVar11,param_2,param_1,lVar9,lVar12,uVar4,lVar7);
          return;
        }
        if (param_4 < 0x24) {
          if (param_4 == 0) {
            if (((int)lVar8 == iVar10) && ((int)lVar11 == (int)lVar12)) {
              FUN_100a3200(param_2,param_1,lVar9,lVar12,uVar4,lVar7);
              return;
            }
            _ScalePixMapCopy(lVar8,lVar11,param_2,param_1,lVar9,lVar12,uVar4,lVar7);
            return;
          }
        }
        else if (param_4 == 0xa4) {
          .glue::GetPortPixMap(in_stack_00000038);
          _ScalePixMapTransparentNormalToDepth__FiiiPUciiiPUcUcPUc
                    (lVar8,lVar11,param_2,param_1,lVar9,lVar12,uVar4,lVar7);
          return;
        }
      }
      else if ((param_4 == 0x324) || ((param_4 < 0x324 && (param_4 == 0x224)))) goto LAB_10054e04;
      goto LAB_10054fcc;
    }
    if (param_4 != 0x824) {
      if (param_4 < 0x824) {
        if (param_4 != 0x624) {
          if (param_4 < 0x624) {
            if (param_4 != 0x524) {
LAB_10054fcc:
              _ErrorTerminate(param_4,(ulonglong)local_7c - 0xe8);
              return;
            }
          }
          else if (param_4 != 0x724) goto LAB_10054fcc;
        }
      }
      else if ((param_4 != 0xa24) && ((0xa23 < param_4 || (param_4 != 0x924)))) goto LAB_10054fcc;
    }
  }
LAB_10054e04:
  if (bVar1) {
    _ScalePixMapTransparentHFlipReMap__FiiiPUciiiPUcs
              (lVar8,lVar11,param_2,param_1,lVar9,lVar12,uVar4,lVar7);
  }
  else if (iVar10 < 4) {
    _ScalePixMapTransparentReMap__FiiiPUciiiPUcs
              (lVar8,lVar11,param_2,param_1,lVar9,lVar12,uVar4,lVar7);
  }
  else {
    FUN_100a3200(lVar8,lVar11,param_2,param_1,lVar9,lVar12,uVar4,lVar7);
  }
  return;
}


// ==== .FlattenPort__9OffScreenFv @ 10055060 ====

undefined8 .debug::_FlattenPort__9OffScreenFv(void)

{
  return 0;
}


// ==== .GetPortCollection__9OffScreenFv @ 100550a0 ====

undefined4 .debug::_GetPortCollection__9OffScreenFv(void)

{
  return DAT_100b884c;
}


// ==== .ForgetPortCollection__9OffScreenFv @ 100550e0 ====

void .debug::_ForgetPortCollection__9OffScreenFv(void)

{
  DAT_100b884c = 0;
  return;
}


// ==== .SetPortCollection__9OffScreenFP14Collection_gdc @ 10055130 ====

void .debug::_SetPortCollection__9OffScreenFP14Collection_gdc(undefined4 param_1)

{
  _DisposePorts__9OffScreenFv();
  if (DAT_100b884c != 0) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(DAT_100b884c,1);
  }
  DAT_100b884c = param_1;
  return;
}


// ==== .EraseToColor__9OffScreenFP4RectP8RGBColor @ 100551e0 ====

void .debug::_EraseToColor__9OffScreenFP4RectP8RGBColor(void)

{
  return;
}


// ==== .InitFromQuilt__9OffScreenFUlPUcUc @ 10055220 ====

undefined8
.debug::_InitFromQuilt__9OffScreenFUlPUcUc(int param_1,undefined8 param_2,undefined8 param_3)

{
  undefined2 uVar1;
  short sVar2;
  undefined2 uVar3;
  undefined2 *puVar4;
  longlong lVar5;
  ulonglong uVar6;
  int iVar7;
  undefined2 uVar8;
  short sVar9;
  undefined8 uVar10;
  uint local_5c;
  uint local_30 [2];
  undefined1 local_28 [40];
  
  uVar10 = 0;
  if (DAT_100b7c60 != 0) {
    lVar5 = _GetPatch__5QuiltFUlUlPUcUcPUl(DAT_100b7c60,0x66726d73,param_2,param_3,0,0);
    if (lVar5 != 0) {
      FUN_100a0700(param_1 + 0x1c,param_3);
      _p2cstr(param_1 + 0x1c);
      uVar6 = .glue::GetPtrSize(lVar5);
      iVar7 = FUN_1009d790();
      *(int *)(param_1 + 0x72) = iVar7;
      if (iVar7 == 0) {
        uVar8 = .glue::MemError();
        _ErrorTerminate(uVar8,(ulonglong)local_5c - 0x6c);
      }
      FUN_1009d960(*(undefined4 *)(param_1 + 0x72),lVar5,uVar6);
      *(short *)(param_1 + 0x5c) = (short)((uVar6 & 0xffffffff) >> 3);
      _ReleasePatch__5QuiltFPv(DAT_100b7c60,lVar5);
      lVar5 = _GetPatch__5QuiltFUlUlPUcUcPUl(DAT_100b7c60,0x50494354,param_2,param_3,1,local_30);
      if (lVar5 != 0) {
        puVar4 = *(undefined2 **)(param_1 + 0x72);
        uVar8 = *puVar4;
        uVar1 = puVar4[1];
        sVar2 = puVar4[2];
        uVar3 = puVar4[3];
        *(undefined2 *)(param_1 + 0x62) = uVar8;
        *(undefined2 *)(param_1 + 100) = uVar1;
        *(short *)(param_1 + 0x66) = sVar2;
        *(undefined2 *)(param_1 + 0x68) = uVar3;
        sVar9 = _IOffScreen__9OffScreenFP4RectPvUs
                          (param_1,local_28,lVar5,
                           (ulonglong)local_30[0] /
                           ((longlong)(short)(sVar2 * *(short *)(param_1 + 0x5c)) & 0xffffffffU) &
                           0xffff);
        if (sVar9 == 0) {
          *(undefined2 *)(param_1 + 0x62) = uVar8;
          uVar10 = 1;
          *(undefined2 *)(param_1 + 100) = uVar1;
          *(short *)(param_1 + 0x66) = sVar2;
          *(undefined2 *)(param_1 + 0x68) = uVar3;
        }
        else {
          _ReleasePatch__5QuiltFPv(DAT_100b7c60,lVar5);
        }
      }
    }
  }
  return uVar10;
}


// ==== .Copy__9OffScreenFP13OpaqueGrafPtrPP7GDevicesP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr @ 10055410 ====

void .debug::
     _Copy__9OffScreenFP13OpaqueGrafPtrPP7GDevicesP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
               (undefined8 param_1,undefined8 param_2,int *param_3,short param_4,short *param_5,
               short *param_6,undefined8 param_7,short param_8)

{
  bool bVar1;
  bool bVar2;
  short sVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined *puVar7;
  short sVar8;
  short sVar9;
  short sVar10;
  ushort uVar14;
  short sVar15;
  longlong lVar11;
  int *piVar13;
  longlong lVar12;
  longlong lVar16;
  longlong lVar17;
  uint uVar18;
  longlong lVar19;
  uint uVar20;
  int iVar21;
  longlong lVar22;
  uint uVar23;
  double dVar24;
  double dVar25;
  undefined4 in_stack_00000038;
  uint local_9c;
  undefined1 local_70 [112];
  
  puVar7 = PTR_DAT_100ab20c;
  uVar14 = _GetScreenDepth(param_3);
  iVar21 = ((int)(short)uVar14 >> 3) + (uint)((short)uVar14 < 0 && (uVar14 & 7) != 0);
  if (param_6[3] == param_6[1]) {
    return;
  }
  if (param_6[2] == *param_6) {
    return;
  }
  iVar4 = *param_3;
  sVar9 = *(short *)(iVar4 + 0x22);
  sVar15 = *(short *)(iVar4 + 0x24);
  sVar10 = *(short *)(iVar4 + 0x26);
  sVar8 = *(short *)(iVar4 + 0x28);
  .glue::OffsetRect(local_70,-sVar15,-sVar9);
  sVar15 = sVar15 + param_8;
  sVar8 = sVar8 + param_8;
  sVar3 = param_6[3];
  bVar1 = sVar3 < param_6[1];
  if (bVar1) {
    param_6[3] = param_6[1];
    param_6[1] = sVar3;
  }
  sVar3 = param_6[2];
  bVar2 = sVar3 < *param_6;
  if (bVar2) {
    param_6[2] = *param_6;
    *param_6 = sVar3;
  }
  sVar3 = param_6[1];
  if (sVar3 < sVar15) {
    sVar15 = sVar15 - sVar3;
    if (bVar1) {
      param_5[3] = param_5[3] -
                   (short)(((int)sVar15 * ((int)param_5[3] - (int)param_5[1])) /
                          ((int)param_6[3] - (int)sVar3));
    }
    else {
      param_5[1] = param_5[1] +
                   (short)(((int)sVar15 * ((int)param_5[3] - (int)param_5[1])) /
                          ((int)param_6[3] - (int)sVar3));
    }
    param_6[1] = param_6[1] + sVar15;
  }
  sVar15 = param_6[3];
  if (sVar8 < sVar15) {
    sVar8 = sVar15 - sVar8;
    if (bVar1) {
      param_5[1] = param_5[1] +
                   (short)(((int)sVar8 * ((int)param_5[3] - (int)param_5[1])) /
                          ((int)sVar15 - (int)param_6[1]));
    }
    else {
      param_5[3] = param_5[3] -
                   (short)(((int)sVar8 * ((int)param_5[3] - (int)param_5[1])) /
                          ((int)sVar15 - (int)param_6[1]));
    }
    param_6[3] = param_6[3] - sVar8;
  }
  sVar15 = *param_6;
  if (sVar15 < sVar9) {
    sVar9 = sVar9 - sVar15;
    if (bVar2) {
      param_5[2] = param_5[2] -
                   (short)(((int)sVar9 * ((int)param_5[2] - (int)*param_5)) /
                          ((int)param_6[2] - (int)sVar15));
    }
    else {
      *param_5 = *param_5 +
                 (short)(((int)sVar9 * ((int)param_5[2] - (int)*param_5)) /
                        ((int)param_6[2] - (int)sVar15));
    }
    *param_6 = *param_6 + sVar9;
  }
  sVar9 = param_6[2];
  if (sVar10 < sVar9) {
    sVar10 = sVar9 - sVar10;
    if (bVar2) {
      *param_5 = *param_5 +
                 (short)(((int)sVar10 * ((int)param_5[2] - (int)*param_5)) /
                        ((int)sVar9 - (int)*param_6));
    }
    else {
      param_5[2] = param_5[2] -
                   (short)(((int)sVar10 * ((int)param_5[2] - (int)*param_5)) /
                          ((int)sVar9 - (int)*param_6));
    }
    param_6[2] = param_6[2] - sVar10;
  }
  uVar5 = (int)*(short *)(**(int **)(*param_3 + 0x16) + 4) & 0x3fff;
  lVar11 = .glue::GetPixBaseAddr();
  piVar13 = (int *).glue::GetPortPixMap(param_2);
  uVar6 = (int)*(short *)(*piVar13 + 4) & 0x3fff;
  lVar12 = .glue::GetPixBaseAddr();
  lVar16 = (longlong)param_5[3] - (longlong)param_5[1];
  lVar11 = lVar11 + (longlong)(int)*param_6 * (longlong)(int)uVar5 +
                    (longlong)(int)param_6[1] * (longlong)iVar21;
  lVar12 = lVar12 + (longlong)param_5[1] + (longlong)(int)*param_5 * (longlong)(int)uVar6;
  lVar17 = (longlong)param_6[3] - (longlong)param_6[1];
  lVar19 = (longlong)param_5[2] - (longlong)*param_5;
  lVar22 = (longlong)param_6[2] - (longlong)*param_6;
  if (lVar16 < 1) {
    return;
  }
  uVar18 = (uint)lVar17;
  if ((int)uVar18 < 1) {
    return;
  }
  uVar20 = (uint)lVar19;
  if ((int)uVar20 < 1) {
    return;
  }
  uVar23 = (uint)lVar22;
  if ((int)uVar23 < 1) {
    return;
  }
  if (param_4 != 0x424) {
    if (param_4 < 0x424) {
      if (param_4 == 0x100) {
        _PixMapSkew__FiiiPUciiiPUcl(lVar16,lVar19,uVar6,lVar12,lVar17,lVar22,uVar5,lVar11);
        return;
      }
      if (param_4 < 0x100) {
        if (param_4 == 0x24) {
          if (bVar1) {
            _ScalePixMapTransparentHFlip__FiiiPUciiiPUc
                      (lVar16,lVar19,uVar6,lVar12,lVar17,lVar22,uVar5,lVar11);
            return;
          }
          dVar25 = *(double *)puVar7;
          dVar24 = *(double *)(puVar7 + 8);
          if ((dVar24 == (double)((float)((double)CONCAT44(0x43300000,uVar18 ^ 0x80000000) - dVar25)
                                 / (float)((double)CONCAT44(0x43300000,(uint)lVar16 ^ 0x80000000) -
                                          dVar25))) &&
             (dVar24 == (double)((float)((double)CONCAT44(0x43300000,uVar23 ^ 0x80000000) - dVar25)
                                / (float)((double)CONCAT44(0x43300000,uVar20 ^ 0x80000000) - dVar25)
                                ))) {
            _PixMapCopy8to16_Transparent(uVar6,lVar12,lVar17,lVar22,uVar5,lVar11);
            return;
          }
          _ScalePixMapTransparent__FiiiPUciiiPUc
                    (lVar16,lVar19,uVar6,lVar12,lVar17,lVar22,uVar5,lVar11);
          return;
        }
        if (param_4 < 0x24) {
          if (param_4 == 0) {
            if (((uint)lVar16 != uVar18) || (uVar20 != uVar23)) {
              _ScalePixMapCopy(lVar16,lVar19,uVar6,lVar12,lVar17,lVar22,uVar5,lVar11);
              return;
            }
            if (iVar21 == 1) {
              FUN_100a3200(uVar6,lVar12,lVar17,lVar22,uVar5,lVar11);
              return;
            }
            _PixMapCopy8to16_NoRestriction(uVar6,lVar12,lVar17,lVar22,uVar5,lVar11);
            return;
          }
        }
        else if (param_4 == 0xa4) {
          .glue::GetPortPixMap(in_stack_00000038);
          _ScalePixMapTransparentNormalToDepth__FiiiPUciiiPUcUcPUc
                    (lVar16,lVar19,uVar6,lVar12,lVar17,lVar22,uVar5,lVar11);
          return;
        }
      }
      else if ((param_4 == 0x324) || ((param_4 < 0x324 && (param_4 == 0x224)))) goto LAB_10055940;
      goto LAB_10055b34;
    }
    if (param_4 != 0x824) {
      if (param_4 < 0x824) {
        if (param_4 != 0x624) {
          if (param_4 < 0x624) {
            if (param_4 != 0x524) {
LAB_10055b34:
              _ErrorTerminate(param_4,(ulonglong)local_9c - 0xe8);
              return;
            }
          }
          else if (param_4 != 0x724) goto LAB_10055b34;
        }
      }
      else if ((param_4 != 0xa24) && ((0xa23 < param_4 || (param_4 != 0x924)))) goto LAB_10055b34;
    }
  }
LAB_10055940:
  if (bVar1) {
    _ScalePixMapTransparentHFlipReMap__FiiiPUciiiPUcs
              (lVar16,lVar19,uVar6,lVar12,lVar17,lVar22,uVar5,lVar11);
  }
  else if ((int)uVar18 < 4) {
    _ScalePixMapTransparentReMap__FiiiPUciiiPUcs
              (lVar16,lVar19,uVar6,lVar12,lVar17,lVar22,uVar5,lVar11);
  }
  else {
    FUN_100a3200(lVar16,lVar19,uVar6,lVar12,lVar17,lVar22,uVar5,lVar11);
  }
  return;
}


// ==== .Copy__9OffScreenFPUcUsPP7GDevicesP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr @ 10055bd0 ====

void .debug::_Copy__9OffScreenFPUcUsPP7GDevicesP4RectP4RectP15OpaqueRgnHandlelP13OpaqueGrafPtr
               (undefined8 param_1,longlong param_2,uint param_3,int *param_4,short param_5,
               short *param_6,short *param_7)

{
  bool bVar1;
  bool bVar2;
  short sVar3;
  uint uVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  longlong lVar9;
  longlong lVar10;
  longlong lVar11;
  int iVar12;
  longlong lVar13;
  longlong lVar14;
  short in_stack_0000003a;
  undefined4 in_stack_0000003c;
  uint local_7c;
  undefined1 local_50 [80];
  
  param_3 = param_3 & 0xffff;
  if (param_7[3] == param_7[1]) {
    return;
  }
  if (param_7[2] == *param_7) {
    return;
  }
  iVar12 = *param_4;
  sVar7 = *(short *)(iVar12 + 0x22);
  sVar5 = *(short *)(iVar12 + 0x24);
  sVar8 = *(short *)(iVar12 + 0x26);
  sVar6 = *(short *)(iVar12 + 0x28);
  .glue::OffsetRect(local_50,-sVar5,-sVar7);
  sVar5 = sVar5 + in_stack_0000003a;
  sVar6 = sVar6 + in_stack_0000003a;
  sVar3 = param_7[3];
  bVar1 = sVar3 < param_7[1];
  if (bVar1) {
    param_7[3] = param_7[1];
    param_7[1] = sVar3;
  }
  sVar3 = param_7[2];
  bVar2 = sVar3 < *param_7;
  if (bVar2) {
    param_7[2] = *param_7;
    *param_7 = sVar3;
  }
  sVar3 = param_7[1];
  if (sVar3 < sVar5) {
    sVar5 = sVar5 - sVar3;
    if (bVar1) {
      param_6[3] = param_6[3] -
                   (short)(((int)sVar5 * ((int)param_6[3] - (int)param_6[1])) /
                          ((int)param_7[3] - (int)sVar3));
    }
    else {
      param_6[1] = param_6[1] +
                   (short)(((int)sVar5 * ((int)param_6[3] - (int)param_6[1])) /
                          ((int)param_7[3] - (int)sVar3));
    }
    param_7[1] = param_7[1] + sVar5;
  }
  sVar5 = param_7[3];
  if (sVar6 < sVar5) {
    sVar6 = sVar5 - sVar6;
    if (bVar1) {
      param_6[1] = param_6[1] +
                   (short)(((int)sVar6 * ((int)param_6[3] - (int)param_6[1])) /
                          ((int)sVar5 - (int)param_7[1]));
    }
    else {
      param_6[3] = param_6[3] -
                   (short)(((int)sVar6 * ((int)param_6[3] - (int)param_6[1])) /
                          ((int)sVar5 - (int)param_7[1]));
    }
    param_7[3] = param_7[3] - sVar6;
  }
  sVar5 = *param_7;
  if (sVar5 < sVar7) {
    sVar7 = sVar7 - sVar5;
    if (bVar2) {
      param_6[2] = param_6[2] -
                   (short)(((int)sVar7 * ((int)param_6[2] - (int)*param_6)) /
                          ((int)param_7[2] - (int)sVar5));
    }
    else {
      *param_6 = *param_6 +
                 (short)(((int)sVar7 * ((int)param_6[2] - (int)*param_6)) /
                        ((int)param_7[2] - (int)sVar5));
    }
    *param_7 = *param_7 + sVar7;
  }
  sVar7 = param_7[2];
  if (sVar8 < sVar7) {
    sVar8 = sVar7 - sVar8;
    if (bVar2) {
      *param_6 = *param_6 +
                 (short)(((int)sVar8 * ((int)param_6[2] - (int)*param_6)) /
                        ((int)sVar7 - (int)*param_7));
    }
    else {
      param_6[2] = param_6[2] -
                   (short)(((int)sVar8 * ((int)param_6[2] - (int)*param_6)) /
                          ((int)sVar7 - (int)*param_7));
    }
    param_7[2] = param_7[2] - sVar8;
  }
  uVar4 = (int)*(short *)((uint *)**(int **)(*param_4 + 0x16) + 1) & 0x3fff;
  lVar10 = (longlong)param_6[3] - (longlong)param_6[1];
  param_2 = param_2 + (longlong)param_6[1] + (longlong)(int)*param_6 * (longlong)(int)param_3;
  lVar9 = (ulonglong)*(uint *)**(int **)(*param_4 + 0x16) +
          (longlong)param_7[1] + (longlong)(int)*param_7 * (longlong)(int)uVar4;
  lVar11 = (longlong)param_7[3] - (longlong)param_7[1];
  lVar13 = (longlong)param_6[2] - (longlong)*param_6;
  lVar14 = (longlong)param_7[2] - (longlong)*param_7;
  if (lVar10 < 1) {
    return;
  }
  iVar12 = (int)lVar11;
  if (iVar12 < 1) {
    return;
  }
  if ((int)lVar13 < 1) {
    return;
  }
  if ((int)lVar14 < 1) {
    return;
  }
  if (param_5 != 0x424) {
    if (param_5 < 0x424) {
      if (param_5 == 0x100) {
        _PixMapSkew__FiiiPUciiiPUcl(lVar10,lVar13,param_3,param_2,lVar11,lVar14,uVar4,lVar9);
        return;
      }
      if (param_5 < 0x100) {
        if (param_5 == 0x24) {
          if (bVar1) {
            _ScalePixMapTransparentHFlip__FiiiPUciiiPUc
                      (lVar10,lVar13,param_3,param_2,lVar11,lVar14,uVar4,lVar9);
            return;
          }
          if (iVar12 < 4) {
            _ScalePixMapTransparent__FiiiPUciiiPUc
                      (lVar10,lVar13,param_3,param_2,lVar11,lVar14,uVar4,lVar9);
            return;
          }
          FUN_100a3200(lVar10,lVar13,param_3,param_2,lVar11,lVar14,uVar4,lVar9);
          return;
        }
        if (param_5 < 0x24) {
          if (param_5 == 0) {
            if (((int)lVar10 == iVar12) && ((int)lVar13 == (int)lVar14)) {
              FUN_100a3200(param_3,param_2,lVar11,lVar14,uVar4,lVar9);
              return;
            }
            _ScalePixMapCopy(lVar10,lVar13,param_3,param_2,lVar11,lVar14,uVar4,lVar9);
            return;
          }
        }
        else if (param_5 == 0xa4) {
          .glue::GetPortPixMap(in_stack_0000003c);
          _ScalePixMapTransparentNormalToDepth__FiiiPUciiiPUcUcPUc
                    (lVar10,lVar13,param_3,param_2,lVar11,lVar14,uVar4,lVar9);
          return;
        }
      }
      else if ((param_5 == 0x324) || ((param_5 < 0x324 && (param_5 == 0x224)))) goto LAB_10056064;
      goto LAB_1005622c;
    }
    if (param_5 != 0x824) {
      if (param_5 < 0x824) {
        if (param_5 != 0x624) {
          if (param_5 < 0x624) {
            if (param_5 != 0x524) {
LAB_1005622c:
              _ErrorTerminate(param_5,(ulonglong)local_7c - 0xe8);
              return;
            }
          }
          else if (param_5 != 0x724) goto LAB_1005622c;
        }
      }
      else if ((param_5 != 0xa24) && ((0xa23 < param_5 || (param_5 != 0x924)))) goto LAB_1005622c;
    }
  }
LAB_10056064:
  if (bVar1) {
    _ScalePixMapTransparentHFlipReMap__FiiiPUciiiPUcs
              (lVar10,lVar13,param_3,param_2,lVar11,lVar14,uVar4,lVar9);
  }
  else if (iVar12 < 4) {
    _ScalePixMapTransparentReMap__FiiiPUciiiPUcs
              (lVar10,lVar13,param_3,param_2,lVar11,lVar14,uVar4,lVar9);
  }
  else {
    FUN_100a3200(lVar10,lVar13,param_3,param_2,lVar11,lVar14,uVar4,lVar9);
  }
  return;
}
