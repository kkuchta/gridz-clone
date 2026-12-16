// ==== .__ct__16PointValueDirectFv @ 1008dd90 ====

undefined4 * .debug::___ct__16PointValueDirectFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__11GaugeDirectFv();
  *param_1 = ppuVar1 + 0xba2;
  *(undefined2 *)(param_1 + 1) = 0x8c;
  return param_1;
}


// ==== .__dt__16PointValueDirectFv @ 1008de10 ====

undefined4 * .debug::___dt__16PointValueDirectFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5258;
    ___dt__11GaugeDirectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__16PointValueDirectFP9WorldItem @ 1008deb0 ====

longlong .debug::_MakeObject__16PointValueDirectFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x15a);
  if (lVar1 != 0) {
    ___ct__16PointValueDirectFv();
  }
  return lVar1;
}


// ==== .AddToScene__16PointValueDirectFP6Camera @ 1008df30 ====

void .debug::_AddToScene__16PointValueDirectFP6Camera(int param_1,undefined8 param_2)

{
  short sVar1;
  undefined1 auStack_110 [272];
  
  _CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
            (*(undefined4 *)(param_1 + 0x130),*(undefined4 *)(param_1 + 0xf2),0,param_1 + 0x13c,
             param_1 + 0x13c);
  _SavePort__9OffScreenFv();
  _Use__9OffScreenFv(*(undefined4 *)(param_1 + 0xf2));
  _SetTextTraits(2,9,0);
  if (*(int *)(param_1 + 0x1c) < 99999) {
    .glue::NumToString(*(int *)(param_1 + 0x1c),auStack_110);
  }
  else {
    .glue::NumToString(99999,auStack_110);
  }
                    /* VCALL slot 0x94: FixTileTypes | StringWidth | TestGrid */
  sVar1 = FUN_100a3200(DAT_100b7d90,auStack_110);
  sVar1 = (short)(((int)(short)(*(short *)(param_1 + 0x142) - *(short *)(param_1 + 0x13e)) -
                  (int)sVar1) / 2);
  FUN_100a3200(DAT_100b7d90,1);
                    /* VCALL slot 0x64: DoTurnLeft | DoTurnRight | MoveTo | SetField |
                       SetRadarOffset | SetScene | SetupSoundSystem | ZMoveBy */
  FUN_100a3200(DAT_100b7d90,sVar1 + 1,0xd);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  FUN_100a3200(DAT_100b7d90,auStack_110);
                    /* VCALL slot 0x98: BuildItemsFromList | FixPickupTypes | TextMode */
  FUN_100a3200(DAT_100b7d90,3);
                    /* VCALL slot 0x64: DoTurnLeft | DoTurnRight | MoveTo | SetField |
                       SetRadarOffset | SetScene | SetupSoundSystem | ZMoveBy */
  FUN_100a3200(DAT_100b7d90,sVar1,0xc);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  FUN_100a3200(DAT_100b7d90,auStack_110);
  _RestorePort__9OffScreenFv();
  if (*(short *)(param_1 + 0xfc) == 0) {
    _AddToScene__10BackgroundFP6Camera(param_1,param_2);
  }
  else {
    _AddToScene__16ForegroundDirectFP6Camera(param_1,param_2);
  }
  return;
}
