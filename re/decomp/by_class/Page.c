// ==== .ChangePages__4PageFs @ 10094230 ====

void .debug::_ChangePages__4PageFs(short param_1)

{
  undefined **ppuVar1;
  ulonglong uVar2;
  undefined **local_3c;
  
  if (DAT_100b8af0 != 0) {
    ppuVar1 = &_toc;
    if (DAT_100b8aec != 0) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200();
      DAT_100b8aec = 0;
      ppuVar1 = local_3c;
    }
    uVar2 = ZEXT48(ppuVar1);
    if (param_1 != -1) {
      _Get__14Collection_gdcFlPl(DAT_100b8af0,param_1,&DAT_100b8aec);
      if (DAT_100b8aec == 0) {
        _ErrorTerminate(param_1,uVar2 + 0x34a8);
      }
      else {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
        FUN_100a3200();
      }
    }
  }
  return;
}


// ==== .GetCurrentPage__4PageFv @ 10094320 ====

undefined4 .debug::_GetCurrentPage__4PageFv(void)

{
  return DAT_100b8aec;
}
