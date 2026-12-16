// ==== .__ct__15NetPGControllerFv @ 100787a0 ====

int * .debug::___ct__15NetPGControllerFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__14UIPGControllerFv();
  *param_1 = (int)(ppuVar1 + 0x6c6);
  return param_1;
}


// ==== .__dt__15NetPGControllerFv @ 10078810 ====

undefined4 * .debug::___dt__15NetPGControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3ee8;
    ___dt__14UIPGControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__15NetPGControllerFP5Thing @ 100788a0 ====

undefined8 .debug::_PrivateChange__15NetPGControllerFP5Thing(int param_1,undefined8 param_2)

{
  char cVar1;
  
  cVar1 = _IsInGame__17PlayerPieceSpriteFv(param_2);
  if (cVar1 == '\0') {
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
    _MoveTo__5ThingFfff((double)*(float *)(param_1 + 0xc0),(double)*(float *)(param_1 + 0xc4),
                        (double)*(float *)(param_1 + 200),param_2);
    _BuildCollisionBox__5ThingFv(param_2);
  }
  _LimitMotion__14UIPGControllerFP5Thing(param_1,param_2);
  return 0;
}


// ==== .SetNextPosition__15NetPGControllerFfff @ 100789b0 ====

void .debug::_SetNextPosition__15NetPGControllerFfff
               (double param_1,double param_2,double param_3,int param_4)

{
  *(float *)(param_4 + 0xc0) = (float)param_1;
  *(float *)(param_4 + 0xc4) = (float)param_2;
  *(float *)(param_4 + 200) = (float)param_3;
  return;
}


// ==== .CheckEnergy__15NetPGControllerFP5Thing @ 10078a00 ====

void .debug::_CheckEnergy__15NetPGControllerFP5Thing(int param_1,longlong param_2)

{
  undefined4 uVar1;
  undefined **ppuVar2;
  char cVar9;
  int iVar6;
  undefined8 uVar3;
  undefined4 uVar7;
  short sVar8;
  longlong lVar4;
  ulonglong uVar5;
  ulonglong unaff_r28;
  short local_140;
  short local_13e [3];
  undefined1 auStack_138 [312];
  
  uVar7 = DAT_100b77c4;
  uVar1 = DAT_100b7720;
  ppuVar2 = &_toc;
  if ((param_2 != 0) && (cVar9 = _IsInGame__17PlayerPieceSpriteFv(param_2), cVar9 != '\0')) {
    cVar9 = _IsMasterNode__7NetGameFv(uVar7);
    if (cVar9 == '\0') {
      uVar7 = _GetCurrentEnergy__17PlayerPieceSpriteFv(param_2);
      *(undefined4 *)(param_1 + 0xa2) = uVar7;
      uVar3 = _GetOwner__11PieceSpriteFv(param_2);
      uVar7 = _GetOwnedTiles__5BoardFs(DAT_100b8abc,uVar3);
      *(undefined4 *)(param_1 + 0x9e) = uVar7;
      sVar8 = _GetMapSize__6GroundFv(DAT_100b8abc);
      *(int *)(param_1 + 0xa6) =
           (int)((ulonglong)(uint)(*(int *)(param_1 + 0x9e) * 100) /
                ((longlong)(int)sVar8 * (longlong)(int)sVar8 & 0xffffffffU));
    }
    else {
      iVar6 = _GetNode__17PlayerPieceSpriteFv(param_2);
      if (iVar6 != 0) {
        uVar3 = _GetPlayerOrder__7NetNodeFv();
        _ComputeEnergy__14UIPGControllerFP17PlayerPieceSpriteUl
                  (param_1,*(undefined4 *)(param_1 + 0xc),ppuVar2[0x19a3]);
        _SendShortOrderMessage__7NetGameFsss
                  (uVar7,uVar3,0x4e,(short)*(undefined4 *)(param_1 + 0xa2));
        uVar7 = _GetCurrentEnergy__17PlayerPieceSpriteFv(param_2);
        *(undefined4 *)(param_1 + 0xa2) = uVar7;
      }
    }
    sVar8 = *(short *)(ppuVar2 + 0x19ba);
    if (sVar8 == 0) {
      unaff_r28 = (ulonglong)*(uint *)(param_1 + 0xa2);
    }
    else if (sVar8 < 0) {
      if (-2 < sVar8) {
        unaff_r28 = (ulonglong)*(uint *)(param_1 + 0x9e);
      }
    }
    else if ((sVar8 < 0x38) && (0x26 < sVar8)) {
      sVar8 = _GetRobotCount__17PlayerPieceSpriteFs(param_2);
      unaff_r28 = (ulonglong)sVar8;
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
                            (uVar1,lVar4 + 0x24,0x14,&DAT_100b3f38,0x11,0xb4);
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
            FUN_100a05e0(auStack_138,s_Num_d____d_100b3f39 + 3,*(undefined2 *)(param_1 + 0xbc));
            _c2pstr(auStack_138);
            _SetText__14TextBackgroundFPUc(*(undefined4 *)(param_1 + 0xb8),auStack_138);
          }
        }
      }
      DAT_100b8ab4 = 999999;
      DAT_100b8ab0 = 0;
    }
    iVar6 = (int)unaff_r28;
    if (iVar6 < DAT_100b8ab4) {
      DAT_100b8ab4 = iVar6;
    }
    if (DAT_100b8ab0 < iVar6) {
      DAT_100b8ab0 = iVar6;
    }
    if (*(int *)(param_1 + 0x92) != 0) {
      _SetPointValue__5ThingFl(*(int *)(param_1 + 0x92),*(undefined4 *)(param_1 + 0xa6));
    }
  }
  return;
}
