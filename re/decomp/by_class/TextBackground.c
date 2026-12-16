// ==== .__ct__14TextBackgroundFv @ 100906a0 ====

undefined4 * .debug::___ct__14TextBackgroundFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10BackgroundFv();
  *param_1 = ppuVar1 + 0xc72;
  *(undefined2 *)((int)param_1 + 0xf6) = 0x24;
  *(undefined1 *)(param_1 + 10) = 1;
  *(undefined2 *)(param_1 + 0x86) = 3;
  *(undefined2 *)((int)param_1 + 0x21a) = 9;
  *(undefined2 *)(param_1 + 0x87) = 1;
  *(undefined1 *)(param_1 + 0x46) = 0;
  _SetForeColor__14TextBackgroundFsss
            (param_1,0xffffffffffffea60,0xffffffffffffea60,0xffffffffffffea60);
  _SetBackColor__14TextBackgroundFsss
            (param_1,0xffffffffffffffff,0xffffffffffffffff,0xffffffffffffffff);
  return param_1;
}


// ==== .__dt__14TextBackgroundFv @ 10090770 ====

undefined4 * .debug::___dt__14TextBackgroundFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5598;
    if (*(int *)((int)param_1 + 0xf2) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)((int)param_1 + 0xf2),1);
      *(undefined4 *)((int)param_1 + 0xf2) = 0;
    }
    ___dt__10BackgroundFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .SetText__14TextBackgroundFPUc @ 10090830 ====

void .debug::_SetText__14TextBackgroundFPUc(int param_1,byte *param_2)

{
  longlong lVar1;
  short sVar2;
  ulonglong uVar3;
  short sVar4;
  undefined2 uVar5;
  short sVar6;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  undefined1 local_28 [40];
  
  FUN_1009d960(param_1 + 0x118,param_2,(ulonglong)*param_2 + 1);
  sVar4 = *(short *)(param_1 + 0x21a);
  lVar1 = (longlong)(int)((int)sVar4 * (*param_2 + 1) * 2);
  uVar3 = lVar1 / 3 + (lVar1 >> 0x3f);
  sVar6 = (short)uVar3 + (short)((uVar3 & 0xffffffff) >> 0x1f);
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  if ((*(int *)(param_1 + 0xf2) != 0) &&
     ((FUN_100a3200(*(int *)(param_1 + 0xf2),&local_30), (int)local_2a - (int)local_2e < (int)sVar6
      || ((int)local_2c - (int)local_30 < (int)(short)(sVar4 + (short)((sVar4 + 1) / 2)))))) {
    if (*(int *)(param_1 + 0xf2) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)(param_1 + 0xf2),1);
    }
    *(undefined4 *)(param_1 + 0xf2) = 0;
  }
  if (*(int *)(param_1 + 0xf2) == 0) {
    .glue::SetRect(&local_30,0,0,sVar6,
                   *(short *)(param_1 + 0x21a) + (short)((*(short *)(param_1 + 0x21a) + 1) / 2));
    uVar3 = FUN_1009c350(0xac);
    if (uVar3 != 0) {
      ___ct__9AnimWorldFv();
    }
    *(int *)(param_1 + 0xf2) = (int)uVar3;
    if ((uVar3 & 0xffffffff) == 0) {
      uVar5 = .glue::MemError();
      _ErrorTerminate(uVar5,&DAT_100b5637);
    }
    else {
      sVar4 = _IOffScreen__9AnimWorldFP4Rect(uVar3,&local_30);
      if (sVar4 != 0) {
        uVar5 = .glue::MemError();
        _ErrorTerminate(uVar5,&DAT_100b5618);
      }
    }
  }
  _SavePort__9OffScreenFv();
  _Use__9OffScreenFv(*(undefined4 *)(param_1 + 0xf2));
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
  FUN_100a3200(*(undefined4 *)(param_1 + 0xf2),param_1 + 0x21e);
  sVar4 = *(short *)(param_1 + 0x21a);
  sVar2 = 0;
  sVar6 = (local_2c - local_30) -
          (short)((int)(((longlong)sVar4 & 0xffffffffU) >> 0x1f) + (int)sVar4 >> 1);
  _SetTextTraits(*(undefined2 *)(param_1 + 0x218),(longlong)sVar4,*(undefined2 *)(param_1 + 0x21c));
  .glue::RGBBackColor(param_1 + 0x21e);
  .glue::TextMode(1);
  if (*(short *)(param_1 + 0x10a) == 0x11) {
    sVar4 = .glue::StringWidth(param_1 + 0x118);
    sVar2 = (short)(((int)local_2a - (int)local_2e) / 2) -
            (short)((int)(((longlong)sVar4 & 0xffffffffU) >> 0x1f) + (int)sVar4 >> 1);
  }
  .glue::RGBForeColor(local_28);
  .glue::MoveTo(sVar2 + 1,sVar6 + 1);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  FUN_100a3200(DAT_100b7d90,param_1 + 0x118);
  .glue::RGBForeColor(param_1 + 0x224);
  .glue::MoveTo(sVar2,sVar6);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  FUN_100a3200(DAT_100b7d90,param_1 + 0x118);
  _RestorePort__9OffScreenFv();
  return;
}


// ==== .SetBackColor__14TextBackgroundFsss @ 10090b60 ====

void .debug::_SetBackColor__14TextBackgroundFsss
               (int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  *(undefined2 *)(param_1 + 0x21e) = param_2;
  *(undefined2 *)(param_1 + 0x220) = param_3;
  *(undefined2 *)(param_1 + 0x222) = param_4;
  _SetText__14TextBackgroundFPUc(param_1,param_1 + 0x118);
  return;
}


// ==== .SetForeColor__14TextBackgroundFsss @ 10090bd0 ====

void .debug::_SetForeColor__14TextBackgroundFsss
               (int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  *(undefined2 *)(param_1 + 0x224) = param_2;
  *(undefined2 *)(param_1 + 0x226) = param_3;
  *(undefined2 *)(param_1 + 0x228) = param_4;
  _SetText__14TextBackgroundFPUc(param_1,param_1 + 0x118);
  return;
}


// ==== .MakeObject__14TextBackgroundFP9WorldItem @ 10090c40 ====

longlong .debug::_MakeObject__14TextBackgroundFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x22a);
  if (lVar1 != 0) {
    ___ct__14TextBackgroundFv();
  }
  return lVar1;
}


// ==== .InitFromFile__14TextBackgroundFPc @ 10090cc0 ====

void .debug::_InitFromFile__14TextBackgroundFPc(undefined8 param_1,undefined8 param_2)

{
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200();
  _c2pstr(param_2);
  _SetText__14TextBackgroundFPUc(param_1,param_2);
  _p2cstr(param_2);
  return;
}


// ==== .SetText__14TextBackgroundFl @ 10090d60 ====

void .debug::_SetText__14TextBackgroundFl(undefined8 param_1,undefined8 param_2)

{
  undefined1 auStack_110 [272];
  
  .glue::NumToString(param_2,auStack_110);
  _SetText__14TextBackgroundFPUc(param_1,auStack_110);
  return;
}


// ==== .SetTextTraits__14TextBackgroundFsss @ 10090de0 ====

void .debug::_SetTextTraits__14TextBackgroundFsss
               (int param_1,short param_2,short param_3,short param_4)

{
  if (param_2 != -1) {
    *(short *)(param_1 + 0x218) = param_2;
  }
  if (param_3 != 0) {
    *(short *)(param_1 + 0x21a) = param_3;
  }
  if (param_4 != -1) {
    *(short *)(param_1 + 0x21c) = param_4;
  }
  _SetText__14TextBackgroundFPUc(param_1,param_1 + 0x118);
  return;
}


// ==== .GetText__14TextBackgroundFPUc @ 10090e70 ====

void .debug::_GetText__14TextBackgroundFPUc(longlong param_1,undefined8 param_2)

{
  _PL_strcpy(param_2,param_1 + 0x118);
  return;
}


// ==== .GetTextFromResource__14TextBackgroundFsssPcP8RGBColorP8RGBColors @ 10090ed0 ====

ulonglong .debug::_GetTextFromResource__14TextBackgroundFsssPcP8RGBColorP8RGBColors
                    (short param_1,short param_2,undefined8 param_3,undefined8 param_4,
                    undefined2 *param_5,undefined2 *param_6,undefined8 param_7)

{
  undefined *puVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  undefined2 uVar4;
  longlong lVar5;
  int local_17c;
  int local_150;
  undefined1 auStack_14c [4];
  char local_148 [328];
  
  puVar1 = PTR_DAT_100ab438;
  uVar2 = _GetMaker__4GameFv(DAT_100b7720);
  uVar3 = FUN_1009c350(0x1c);
  if (uVar3 != 0) {
    ___ct__14Collection_gdcFv();
  }
  if ((uVar3 & 0xffffffff) == 0) {
    uVar4 = .glue::MemError();
    _ErrorTerminate(uVar4,local_17c + 0x3283);
  }
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200(uVar3,10);
  lVar5 = 1;
  do {
    .glue::GetIndString(local_148,param_3,lVar5);
    if (local_148[0] != '\0') {
      _MakeSprite__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem
                ((double)(float)((double)CONCAT44(0x43300000,(int)param_1 ^ 0x80000000) -
                                **(double **)(local_17c + -0x6f9c)),
                 (double)(float)((double)CONCAT44(0x43300000,(int)param_2 ^ 0x80000000) -
                                **(double **)(local_17c + -0x6f9c)),(double)*(float *)puVar1,uVar2,
                 &local_150,auStack_14c,0xb4,6);
      if (local_150 != 0) {
        _SetBackColor__14TextBackgroundFsss(local_150,*param_6,param_6[1],param_6[2]);
        _SetForeColor__14TextBackgroundFsss(local_150,*param_5,param_5[1],param_5[2]);
        _SetPositioningMode__10BackgroundFs(local_150,param_7);
        _SetText__14TextBackgroundFPUc(local_150,local_148);
        _SetType__5ThingFs(local_150,2);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200(uVar3,local_150);
      }
      lVar5 = lVar5 + 1;
      param_2 = param_2 + 0xe;
    }
  } while (local_148[0] != '\0');
  return uVar3;
}
