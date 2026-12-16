// ==== .__ct__11ScoreDirectFv @ 1006f280 ====

undefined4 * .debug::___ct__11ScoreDirectFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16ForegroundDirectFv();
  *param_1 = ppuVar1 + 0x48e;
  *(undefined1 *)(param_1 + 0x4c) = 0;
  *(undefined2 *)(param_1 + 0x54) = 0xc;
  return param_1;
}


// ==== .__dt__11ScoreDirectFv @ 1006f300 ====

undefined4 * .debug::___dt__11ScoreDirectFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3608;
    ___dt__16ForegroundDirectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .AddToScene__11ScoreDirectFP6Camera @ 1006f390 ====

void .debug::_AddToScene__11ScoreDirectFP6Camera(int param_1)

{
  float fVar1;
  float fVar2;
  undefined1 local_130 [8];
  undefined1 auStack_128 [296];
  
  fVar1 = *(float *)(param_1 + 0x7c);
  fVar2 = *(float *)(param_1 + 0x80);
  if (DAT_100b7d90 != 0) {
    _SavePort__9OffScreenFv();
                    /* VCALL slot 0xa0: SetTexture | TestBullets | Use */
    FUN_100a3200();
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
    FUN_100a3200(DAT_100b7d90,local_130);
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
    FUN_100a3200();
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
    FUN_100a3200(DAT_100b7d90,param_1 + 0x122);
                    /* VCALL slot 0x88: CheckISpStates | CheckTileObstacles | DrawInsideNumbers |
                       InitMissile | LoadMap | SetBackColor | SetFadeIn | SetFrameBG | zInitFromFile
                       | zProject */
    FUN_100a3200(DAT_100b7d90,param_1 + 0x11c);
    _SetTextTraits(4,*(undefined2 *)(param_1 + 0x150),0);
                    /* VCALL slot 0x64: DoTurnLeft | DoTurnRight | MoveTo | SetField |
                       SetRadarOffset | SetScene | SetupSoundSystem | ZMoveBy */
    FUN_100a3200(DAT_100b7d90,(short)(int)fVar1,(short)(int)fVar2);
    if (*(char *)(param_1 + 0x130) == '\0') {
      FUN_100a05e0(auStack_128,s__09ld_100b3688,*(undefined4 *)(param_1 + 0x1c));
    }
    else {
      FUN_100a05e0(auStack_128,s__s___5ld_100b368e,param_1 + 0x130,*(undefined4 *)(param_1 + 0x1c));
    }
    _c2pstr(auStack_128);
                    /* VCALL slot 0x98: BuildItemsFromList | FixPickupTypes | TextMode */
    FUN_100a3200(DAT_100b7d90,0);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    FUN_100a3200(DAT_100b7d90,auStack_128);
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
    FUN_100a3200();
    _RestorePort__9OffScreenFv();
  }
  return;
}


// ==== .MakeObject__11ScoreDirectFP9WorldItem @ 1006f580 ====

longlong .debug::_MakeObject__11ScoreDirectFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x152);
  if (lVar1 != 0) {
    ___ct__11ScoreDirectFv();
  }
  return lVar1;
}
