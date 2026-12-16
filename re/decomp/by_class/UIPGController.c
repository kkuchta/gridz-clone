// ==== .__ct__14UIPGControllerFv @ 100777d0 ====

int * .debug::___ct__14UIPGControllerFv(int *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  
  puVar3 = PTR_DAT_100ab374;
  ppuVar4 = &_toc;
  ___ct__14UI3DControllerFv();
  uVar1 = *(undefined4 *)puVar3;
  *param_1 = (int)(ppuVar4 + 0x6a8);
  uVar2 = *(undefined4 *)(puVar3 + 4);
  *(undefined4 *)((int)param_1 + 0x8a) = 0;
  *(undefined4 *)((int)param_1 + 0x8e) = 0;
  *(undefined4 *)((int)param_1 + 0x92) = 0;
  *(undefined4 *)((int)param_1 + 0x96) = 0;
  *(undefined4 *)((int)param_1 + 0x9a) = 0;
  *(undefined4 *)((int)param_1 + 0x9e) = 0;
  *(undefined4 *)((int)param_1 + 0xa2) = 0;
  *(undefined4 *)((int)param_1 + 0xa6) = 0;
  *(undefined4 *)((int)param_1 + 0xaa) = 0xffffffff;
  *(undefined4 *)((int)param_1 + 0xae) = 0xffffffff;
  param_1[0x2e] = 0;
  *(undefined2 *)(param_1 + 0x2f) = 0xffff;
  *(undefined2 *)((int)param_1 + 0xbe) = 0xffff;
  *(undefined2 *)((int)param_1 + 0xb6) = 2;
  *(undefined4 *)((int)param_1 + 0x7a) = uVar1;
  *(undefined4 *)((int)param_1 + 0x7e) = uVar2;
  *(undefined4 *)((int)param_1 + 0x82) = uVar1;
  return param_1;
}


// ==== .__dt__14UIPGControllerFv @ 100778a0 ====

undefined4 * .debug::___dt__14UIPGControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3e70;
    ___dt__14UI3DControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__14UIPGControllerFP5Thing @ 10077930 ====

undefined8 .debug::_PrivateChange__14UIPGControllerFP5Thing(int param_1,undefined8 param_2)

{
  short sVar1;
  char cVar2;
  undefined8 unaff_r30;
  undefined1 auStack_30 [12];
  undefined1 auStack_24 [36];
  
  _GetPosition__5ThingFP5RwV3d(param_2,auStack_30);
  sVar1 = *(short *)(param_1 + 0xb6) + -1;
  *(short *)(param_1 + 0xb6) = sVar1;
  if (sVar1 < 1) {
    *(undefined2 *)(param_1 + 0xb6) = 0;
    unaff_r30 = _PrivateChange__14UI3DControllerFP5Thing(param_1,param_2);
  }
  _GetPosition__5ThingFP5RwV3d(param_2,auStack_24);
  cVar2 = _RwEqualPoint(auStack_30,auStack_24);
  if (cVar2 != '\0') {
    _CheckAutoScroll__14UIPGControllerFv(param_1);
  }
  _CheckDisplayKeys__14UIPGControllerFv(param_1);
  cVar2 = _IsInGame__17PlayerPieceSpriteFv(param_2);
  if (cVar2 == '\0') {
    if (*(int *)(param_1 + 0x8a) != 0) {
      _SetEnergyValue__19VerticalGuageDirectFl(*(int *)(param_1 + 0x8a),0xffffffffffffffff);
    }
    if (*(int *)(param_1 + 0x92) != 0) {
      _SetPointValue__5ThingFl(*(int *)(param_1 + 0x92),0);
    }
  }
  else {
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
    FUN_100a3200(param_1,param_2);
  }
  _LimitMotion__14UIPGControllerFP5Thing(param_1,param_2);
  return unaff_r30;
}


// ==== .LimitMotion__14UIPGControllerFP5Thing @ 10077aa0 ====

void .debug::_LimitMotion__14UIPGControllerFP5Thing(undefined8 param_1,longlong param_2)

{
  float local_40;
  float local_3c;
  float local_38;
  float local_34 [2];
  float local_2c;
  float local_28 [2];
  float local_20;
  
  if (param_2 != 0) {
    _GetLimits__10Sprite_gdcFP5RwV3dP5RwV3d(param_2,local_34,local_28);
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
    FUN_100a3200(param_2);
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
    FUN_100a3200(param_1,local_34,local_28);
    _GetPosition__5ThingFP5RwV3d(param_2,&local_40);
    if (local_40 < local_34[0]) {
      local_40 = local_34[0];
    }
    if (local_38 < local_2c) {
      local_38 = local_2c;
    }
    if (local_28[0] < local_40) {
      local_40 = local_28[0];
    }
    if (local_20 < local_38) {
      local_38 = local_20;
    }
    _MoveTo__5ThingFfff((double)local_40,(double)local_3c,(double)local_38,param_2);
  }
  return;
}


// ==== .CheckEnergy__14UIPGControllerFP5Thing @ 10077bd0 ====

void .debug::_CheckEnergy__14UIPGControllerFP5Thing(int param_1,longlong param_2)

{
  undefined4 uVar1;
  undefined **ppuVar2;
  char cVar8;
  undefined4 uVar6;
  undefined8 uVar3;
  short sVar7;
  longlong lVar4;
  ulonglong uVar5;
  ulonglong unaff_r28;
  int iVar9;
  short local_140;
  short local_13e [3];
  undefined1 auStack_138 [312];
  
  iVar9 = DAT_100b77c4;
  uVar1 = DAT_100b7720;
  ppuVar2 = &_toc;
  if ((param_2 != 0) && (cVar8 = _IsGameOver__13PowerGridGameFv(DAT_100b7720), cVar8 == '\0')) {
    if (iVar9 == 0) {
      _ComputeEnergy__14UIPGControllerFP17PlayerPieceSpriteUl(param_1,param_2,DAT_100b8a5c);
      uVar6 = _AddEnergy__17PlayerPieceSpriteFUl(param_2,*(undefined4 *)(param_1 + 0xa2));
      *(undefined4 *)(param_1 + 0xa2) = uVar6;
    }
    else {
      cVar8 = _IsMasterNode__7NetGameFv(iVar9);
      if (cVar8 == '\0') {
        uVar6 = _AddEnergy__17PlayerPieceSpriteFUl(param_2,*(undefined4 *)(param_1 + 0xa2));
        *(undefined4 *)(param_1 + 0xa2) = uVar6;
      }
      else {
        _ComputeEnergy__14UIPGControllerFP17PlayerPieceSpriteUl(param_1,param_2,DAT_100b8a5c);
        uVar6 = _AddEnergy__17PlayerPieceSpriteFUl(param_2,*(undefined4 *)(param_1 + 0xa2));
        *(undefined4 *)(param_1 + 0xa2) = uVar6;
      }
      _SendCurrentEnergy__12GridzNetGameFUl(iVar9,*(undefined4 *)(param_1 + 0xa2));
      uVar3 = _GetOwner__11PieceSpriteFv(param_2);
      uVar6 = _GetOwnedTiles__5BoardFs(DAT_100b8abc,uVar3);
      *(undefined4 *)(param_1 + 0x9e) = uVar6;
      sVar7 = _GetMapSize__6GroundFv(DAT_100b8abc);
      *(int *)(param_1 + 0xa6) =
           (int)((ulonglong)(uint)(*(int *)(param_1 + 0x9e) * 100) /
                ((longlong)(int)sVar7 * (longlong)(int)sVar7 & 0xffffffffU));
    }
    sVar7 = *(short *)(ppuVar2 + 0x19ba);
    if (sVar7 == 0) {
      unaff_r28 = (ulonglong)*(uint *)(param_1 + 0xa2);
    }
    else if (sVar7 < 0) {
      if (-2 < sVar7) {
        unaff_r28 = (ulonglong)*(uint *)(param_1 + 0x9e);
      }
    }
    else if ((sVar7 < 0x38) && (0x26 < sVar7)) {
      sVar7 = _GetRobotCount__17PlayerPieceSpriteFs(param_2);
      unaff_r28 = (ulonglong)sVar7;
    }
    *(undefined4 *)(param_1 + 0xa2) = 0;
    if (*(int *)(param_1 + 0x8a) != 0) {
      _SetEnergyValue__19VerticalGuageDirectFl(*(int *)(param_1 + 0x8a),unaff_r28);
    }
    if (*(int *)(param_1 + 0x8e) != 0) {
      _GetTokens__17PlayerPieceSpriteFPsPs(param_2,&local_140,local_13e);
      _SetPointValue__5ThingFl(*(undefined4 *)(param_1 + 0x8e),local_140 + local_13e[0]);
                    /* VCALL slot 0x88: CheckISpStates | CheckTileObstacles | DrawInsideNumbers |
                       InitMissile | LoadMap | SetBackColor | SetFadeIn | SetFrameBG | zInitFromFile
                       | zProject */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x8e),0xfffffffffffffffe);
      _SetDisplayRange__15EnergyBarDirectFll(*(undefined4 *)(param_1 + 0x8e),0,0xb4);
      if ((local_140 != *(short *)(param_1 + 0xbc)) || (local_13e[0] != *(short *)(param_1 + 0xbe)))
      {
        *(short *)(param_1 + 0xbc) = local_140;
        *(short *)(param_1 + 0xbe) = local_13e[0];
        if (*(int *)(param_1 + 0xb8) == 0) {
          _GetScene__4GameFv(uVar1);
          lVar4 = _GetHorizontalShift__7PGSceneFv();
          uVar5 = _MakeTextLine__13PowerGridGameFssPUcss
                            (uVar1,lVar4 + 0x24,0x14,&DAT_100b3ec0,0x11,0xb4);
          *(int *)(param_1 + 0xb8) = (int)uVar5;
          if ((uVar5 & 0xffffffff) != 0) {
            _SetType__5ThingFs(uVar5,2);
          }
        }
        if (*(int *)(param_1 + 0xb8) != 0) {
          if (*(short *)(param_1 + 0xbe) == 0) {
            _SetText__14TextBackgroundFl(*(int *)(param_1 + 0xb8),*(undefined2 *)(param_1 + 0xbc));
          }
          else {
            FUN_100a05e0(auStack_138,s_Num_d____d_100b3ec1 + 3,*(undefined2 *)(param_1 + 0xbc));
            _c2pstr(auStack_138);
            _SetText__14TextBackgroundFPUc(*(undefined4 *)(param_1 + 0xb8),auStack_138);
          }
        }
      }
      DAT_100b8ab4 = 999999;
      DAT_100b8ab0 = 0;
    }
    iVar9 = (int)unaff_r28;
    if (iVar9 < DAT_100b8ab4) {
      DAT_100b8ab4 = iVar9;
    }
    if (DAT_100b8ab0 < iVar9) {
      DAT_100b8ab0 = iVar9;
    }
    if (*(int *)(param_1 + 0x92) != 0) {
      _SetPointValue__5ThingFl(*(int *)(param_1 + 0x92),*(undefined4 *)(param_1 + 0xa6));
    }
  }
  return;
}


// ==== .SetEnergyDisplay__14UIPGControllerFP5Thing @ 10077f60 ====

void .debug::_SetEnergyDisplay__14UIPGControllerFP5Thing(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x8a) = param_2;
  return;
}


// ==== .SetInputDisplay__14UIPGControllerFP5Thing @ 10077fb0 ====

void .debug::_SetInputDisplay__14UIPGControllerFP5Thing(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x8e) = param_2;
  return;
}


// ==== .SetPercentDisplay__14UIPGControllerFP5Thing @ 10078000 ====

void .debug::_SetPercentDisplay__14UIPGControllerFP5Thing(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x92) = param_2;
  return;
}


// ==== .SetHomeTile__14UIPGControllerFll @ 10078050 ====

void .debug::_SetHomeTile__14UIPGControllerFll(int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + 0xaa) = param_2;
  *(undefined4 *)(param_1 + 0xae) = param_3;
  return;
}


// ==== .GetPercentOwned__14UIPGControllerFv @ 10078090 ====

undefined4 .debug::_GetPercentOwned__14UIPGControllerFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0xa6);
}


// ==== .ExpandLimits__14UIPGControllerFP5RwV3dP5RwV3d @ 100780d0 ====

void .debug::_ExpandLimits__14UIPGControllerFP5RwV3dP5RwV3d
               (undefined8 param_1,int param_2,int param_3)

{
  float fVar1;
  undefined *puVar2;
  short sVar3;
  
  puVar2 = PTR_DAT_100ab374;
  sVar3 = 4;
  if (DAT_100b76b8 != 0) {
    sVar3 = _GetScreenMode__8GDCPrefsFv();
  }
  if (sVar3 == 5) {
    fVar1 = *(float *)(puVar2 + 0x14);
    *(float *)(param_2 + 8) = *(float *)(puVar2 + 0x10) * DAT_100b774c + *(float *)(param_2 + 8);
    *(float *)(param_3 + 8) = fVar1 * DAT_100b774c + *(float *)(param_3 + 8);
  }
  else if (sVar3 < 5) {
    if (3 < sVar3) {
      fVar1 = *(float *)(puVar2 + 0xc);
      *(float *)(param_2 + 8) = *(float *)(puVar2 + 8) * DAT_100b774c + *(float *)(param_2 + 8);
      *(float *)(param_3 + 8) = fVar1 * DAT_100b774c + *(float *)(param_3 + 8);
    }
  }
  else if (sVar3 < 7) {
    fVar1 = *(float *)(puVar2 + 0x1c);
    *(float *)(param_2 + 8) = *(float *)(puVar2 + 0x18) * DAT_100b774c + *(float *)(param_2 + 8);
    *(float *)(param_3 + 8) = fVar1 * DAT_100b774c + *(float *)(param_3 + 8);
  }
  return;
}


// ==== .CheckDisplayKeys__14UIPGControllerFv @ 10078230 ====

void .debug::_CheckDisplayKeys__14UIPGControllerFv(void)

{
  bool bVar1;
  undefined **ppuVar2;
  
  ppuVar2 = &_toc;
  _GetCurrentKeyboardSnapShot();
  bVar1 = DAT_100b8ab8 != 0;
  DAT_100b8ab8 = 0;
  if (bVar1) {
    ppuVar2[0x19b9] = (undefined *)0x0;
    ppuVar2[0x19b8] = (undefined *)0xf423f;
  }
  return;
}


// ==== .CheckAutoScroll__14UIPGControllerFv @ 100782d0 ====

void .debug::_CheckAutoScroll__14UIPGControllerFv(int param_1)

{
  float fVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined8 uVar4;
  char cVar6;
  int iVar5;
  char cVar7;
  double dVar8;
  undefined1 local_50 [4];
  short local_4c;
  short local_4a;
  undefined1 auStack_48 [12];
  undefined1 auStack_3c [12];
  float local_30 [2];
  float local_28;
  
  puVar3 = PTR_DAT_100ab374;
  puVar2 = PTR_DAT_100ab36c;
  cVar7 = '\0';
  if ((*(int *)(param_1 + 0x96) != 0) && (*(int *)(param_1 + 0x9a) != 0)) {
    _GetCurrentMouseLoc__4GameFv(&local_4c,DAT_100b7720);
    uVar4 = _GetScene__4GameFv(DAT_100b7720);
    cVar6 = _IsPointInView__9HalfSceneFP5Point(uVar4,local_50);
    iVar5 = _GetController__5ThingFv(*(undefined4 *)(param_1 + 0x9a));
    if (iVar5 != 0) {
      cVar7 = _IsMouseDown__16UIGroundLocationFv();
    }
    if ((((cVar7 == '\0') && (cVar6 != '\0')) && (0x1f < local_4c)) && (0 < local_4a)) {
      _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0x96),auStack_48);
      _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0x9a),auStack_3c);
      _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(auStack_3c,auStack_48,local_30);
      dVar8 = (double)_VectorMagnitude__FP5RwV3d(local_30);
      fVar1 = *(float *)(puVar3 + 0x24);
      *(float *)(param_1 + 0xb2) = (float)dVar8;
      if (fVar1 <= (float)dVar8) {
        iVar5 = _GetCurrentKeyboardSnapShot();
        if ((*(byte *)(iVar5 + 7) & 1) == 0) {
          _RwScaleVector__FP5RwV3ddP5RwV3d(*(undefined8 *)(puVar2 + 8));
        }
        else {
          _RwScaleVector__FP5RwV3ddP5RwV3d(*(undefined8 *)puVar2);
        }
        _MoveBy__5ThingFfffUc
                  ((double)local_30[0],(double)*(float *)(puVar3 + 0x20),(double)local_28,
                   *(undefined4 *)(param_1 + 0xc));
      }
    }
  }
  return;
}


// ==== .DrawDebugInfo__14UIPGControllerFP6Window @ 100784a0 ====

void .debug::_DrawDebugInfo__14UIPGControllerFP6Window(int param_1,undefined8 param_2)

{
  undefined4 local_12c;
  undefined1 auStack_110 [272];
  
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0xb2) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b3ecc,s_Scroll_Distance_100b3ed8,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0xb2) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  return;
}


// ==== .CheckFiring__14UIPGControllerFP5ThingPUc @ 10078540 ====

undefined8 .debug::_CheckFiring__14UIPGControllerFP5ThingPUc(void)

{
  return 0;
}


// ==== .ClearBar__14UIPGControllerFv @ 10078590 ====

void .debug::_ClearBar__14UIPGControllerFv(int param_1)

{
  if (*(int *)(param_1 + 0x8a) != 0) {
    _SetEnergyValue__19VerticalGuageDirectFl(*(int *)(param_1 + 0x8a),0xffffffffffffffff);
  }
  if (*(int *)(param_1 + 0x92) != 0) {
    _SetPointValue__5ThingFl(*(int *)(param_1 + 0x92),0);
  }
  return;
}


// ==== .ComputeEnergy__14UIPGControllerFP17PlayerPieceSpriteUl @ 10078620 ====

void .debug::_ComputeEnergy__14UIPGControllerFP17PlayerPieceSpriteUl
               (int param_1,undefined8 param_2,int param_3)

{
  ulonglong uVar1;
  undefined **ppuVar2;
  undefined8 uVar3;
  undefined4 uVar4;
  short sVar5;
  double dVar6;
  
  ppuVar2 = &_toc;
  uVar3 = _GetOwner__11PieceSpriteFv(param_2);
  uVar4 = _GetOwnedTiles__5BoardFs(DAT_100b8abc,uVar3);
  *(undefined4 *)(param_1 + 0x9e) = uVar4;
  sVar5 = _GetMapSize__6GroundFv(DAT_100b8abc);
  dVar6 = *(double *)(ppuVar2[-0x1c19] + 0x10);
  uVar1 = (ulonglong)(uint)(*(int *)(param_1 + 0x9e) * 100) /
          ((longlong)(int)sVar5 * (longlong)(int)sVar5 & 0xffffffffU);
  *(int *)(param_1 + 0xa6) = (int)uVar1;
  dVar6 = .glue::sqrt((double)(float)((double)CONCAT44(0x43300000,
                                                       ((uint)((uVar1 & 0x7fffffff) * 0x155555556 >>
                                                              0x21) + 1) * param_3) - dVar6));
  *(int *)(param_1 + 0xa2) = *(int *)(param_1 + 0xa2) + (int)dVar6;
  return;
}


// ==== .AddNewEnergy__14UIPGControllerFUl @ 10078750 ====

void .debug::_AddNewEnergy__14UIPGControllerFUl(int param_1,int param_2)

{
  *(int *)(param_1 + 0xa2) = *(int *)(param_1 + 0xa2) + param_2;
  return;
}
