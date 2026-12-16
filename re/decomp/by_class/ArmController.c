// ==== .__ct__13ArmControllerFv @ 1007aa10 ====

undefined4 * .debug::___ct__13ArmControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  short sVar4;
  
  ppuVar1 = &_toc;
  ___ct__16HammerControllerFv();
  *param_1 = ppuVar1 + 0x7f8;
  *(undefined2 *)(param_1 + 1) = 0x33;
  *(undefined2 *)((int)param_1 + 0xde) = 0;
  *(undefined2 *)(param_1 + 0x39) = 0xffff;
  *(undefined1 *)(param_1 + 0x37) = 0;
  param_1[0x38] = 0;
  puVar3 = param_1;
  puVar2 = param_1;
  for (sVar4 = 0; sVar4 < 9; sVar4 = sVar4 + 3) {
    *(undefined4 *)((int)puVar3 + 0xa6) = 0;
    *(undefined2 *)((int)puVar2 + 0xca) = 0xffff;
    *(undefined4 *)((int)puVar3 + 0xaa) = 0;
    *(undefined2 *)(puVar2 + 0x33) = 0xffff;
    *(undefined4 *)((int)puVar3 + 0xae) = 0;
    puVar3 = puVar3 + 3;
    *(undefined2 *)((int)puVar2 + 0xce) = 0xffff;
    puVar2 = (undefined4 *)((int)puVar2 + 6);
  }
  return param_1;
}


// ==== .__dt__13ArmControllerFv @ 1007aae0 ====

undefined4 * .debug::___dt__13ArmControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b43b0;
    _DisposeWhip__13ArmControllerFv();
    ___dt__16HammerControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__13ArmControllerFP5Thing @ 1007ab80 ====

undefined8 .debug::_PrivateChange__13ArmControllerFP5Thing(int param_1,longlong param_2)

{
  short sVar1;
  undefined *puVar2;
  longlong lVar3;
  ulonglong uVar4;
  short sVar6;
  int iVar5;
  short sVar7;
  int iVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  float local_60;
  float local_5c;
  float local_58;
  undefined1 auStack_54 [4];
  float local_50;
  
  puVar2 = PTR_DAT_100ab3a4;
  uVar4 = ZEXT48(&_toc);
  if (param_2 != 0) {
    _PrivateChange__16FollowControllerFP5Thing();
    if (*(int *)(param_1 + 0x7e) == 0) {
      _DisposeWhip__13ArmControllerFv(param_1);
      _UseThing__5ThingFUc(*(undefined4 *)(param_1 + 0xc),0);
      if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(*(int *)(param_1 + 0xc),1);
      }
      *(undefined4 *)(param_1 + 0xc) = 0;
    }
    else {
      sVar6 = _GetOwner__11PieceSpriteFv();
      if (sVar6 != *(short *)(param_1 + 0xe4)) {
        _SetOwner__13ArmControllerFs(param_1);
      }
      if (*(char *)(param_1 + 0xdc) != '\0') {
        lVar3 = (ulonglong)*(uint *)(param_1 + 0xe0) - (ulonglong)*(uint *)((int)uVar4 + 0x668c);
        *(int *)(param_1 + 0xe0) = (int)lVar3;
        if (lVar3 < 1) {
          *(undefined4 *)(param_1 + 0xe0) = 8;
          sVar6 = *(short *)(param_1 + 0xde) + 1;
          *(short *)(param_1 + 0xde) = sVar6;
          if (0xd < sVar6) {
            *(undefined2 *)(param_1 + 0xde) = 0;
            *(undefined1 *)(param_1 + 0xdc) = 0;
          }
          _CheckTarget__16FollowControllerFv(param_1);
          if (*(int *)(param_1 + 0x7e) != 0) {
            if (*(short *)(param_1 + 0xde) == 6) {
              _StartSoundEffectIfInScene__11SoundSystemFsP5Thing
                        (*(undefined4 *)((int)uVar4 + 0x5354),0x697c);
            }
            if (*(short *)(param_1 + 0xde) == 7) {
              _SetType__5ThingFs(*(undefined4 *)(param_1 + 0xc6),0x23);
              _Spark__11TrailSpriteFP5Thing(*(undefined4 *)(param_1 + 0xc6));
            }
            else {
              _SetType__5ThingFs(*(undefined4 *)(param_1 + 0xc6),0);
            }
          }
        }
      }
      iVar5 = _GetInUseIndex__5ThingFv(*(undefined4 *)(param_1 + 0x7e));
      if (iVar5 == -1) {
        _HideWhip__13ArmControllerFv(param_1);
      }
      else {
        _ShowWhip__13ArmControllerFv(param_1);
      }
      _GetPosition__5ThingFP5RwV3d(param_2,&local_60);
      _GetRotation__5ThingFP5RwV3d(param_2,auStack_54);
      dVar9 = (double)_AddAngle((double)local_50,(double)*(float *)puVar2);
      dVar10 = (double)_FastSinDegrees((double)(float)dVar9);
      dVar9 = (double)_FastCosDegrees((double)(float)dVar9);
      iVar5 = *(short *)(param_1 + 0xde) * 0x24;
      sVar1 = *(short *)(&DAT_100b41b8 + iVar5);
      sVar6 = *(short *)(iVar5 + 0x100b41ba);
      iVar8 = 0;
      iVar5 = param_1;
      for (sVar7 = 0; sVar7 < 9; sVar7 = sVar7 + 1) {
        if (*(int *)(iVar5 + 0xa6) != 0) {
          dVar11 = **(double **)((int)uVar4 + -0x7030);
          dVar12 = (double)((float)((double)CONCAT44(0x43300000,
                                                     (int)(short)(*(short *)(&DAT_100b41b8 +
                                                                            iVar8 + *(short *)(
                                                  param_1 + 0xde) * 0x24) - sVar1) ^ 0x80000000) -
                                   dVar11) / *(float *)(puVar2 + 4));
          _MoveTo__5ThingFfff((double)(local_60 + (float)(dVar12 * dVar10)),
                              (double)(*(float *)(puVar2 + 8) +
                                      (local_5c -
                                      (float)((double)CONCAT44(0x43300000,
                                                               (int)(short)(*(short *)((int)(&
                                                  DAT_100b41b8 +
                                                  iVar8 + *(short *)(param_1 + 0xde) * 0x24) + 2) -
                                                  sVar6) ^ 0x80000000) - dVar11) /
                                      *(float *)(puVar2 + 4))),
                              (double)(local_58 + (float)(dVar12 * dVar9)));
        }
        iVar8 = iVar8 + 4;
        iVar5 = iVar5 + 4;
      }
      _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0xc6));
    }
  }
  return 1;
}


// ==== .MakeObject__13ArmControllerFP9WorldItem @ 1007aec0 ====

ulonglong .debug::_MakeObject__13ArmControllerFP9WorldItem(void)

{
  ulonglong uVar1;
  
  uVar1 = FUN_1009c350(0xe6);
  if (uVar1 != 0) {
    ___ct__13ArmControllerFv();
  }
  if ((uVar1 & 0xffffffff) != 0) {
    _MakeWhip__13ArmControllerFv(uVar1);
  }
  return uVar1;
}


// ==== .DrawDebugInfo__13ArmControllerFP6Window @ 1007af50 ====

void .debug::_DrawDebugInfo__13ArmControllerFP6Window(int param_1,undefined8 param_2)

{
  undefined1 auStack_110 [272];
  
  FUN_100a05e0(auStack_110,s__s____d_100b4400,s_Frame_Number_100b4408,
               *(undefined2 *)(param_1 + 0xde));
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  return;
}


// ==== .MakeWhip__13ArmControllerFv @ 1007afe0 ====

void .debug::_MakeWhip__13ArmControllerFv(int param_1)

{
  undefined *puVar1;
  int iVar2;
  undefined2 uVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  
  puVar1 = PTR_DAT_100ab3a4;
  iVar5 = param_1;
  iVar6 = param_1;
  for (sVar4 = 0; sVar4 < 9; sVar4 = sVar4 + 1) {
    iVar2 = _MakeWhipPulse__13PowerGridGameFs(DAT_100b7720,1);
    *(int *)(iVar5 + 0xa6) = iVar2;
    if (iVar2 != 0) {
      uVar3 = _GetObjectID__9GDCObjectFv();
      *(undefined2 *)(iVar6 + 0xca) = uVar3;
    }
    iVar5 = iVar5 + 4;
    iVar6 = iVar6 + 2;
  }
  _SetVector((double)*(float *)(puVar1 + 0xc),(double)*(float *)(puVar1 + 0x10),
             (double)*(float *)(puVar1 + 0xc),&local_40);
  _SetVector((double)*(float *)(puVar1 + 0xc),(double)*(float *)(puVar1 + 0x10),
             (double)*(float *)(puVar1 + 0xc),&local_34);
  _SetBLLnFUROffsets__5ThingF5RwV3d5RwV3d
            (*(undefined4 *)(param_1 + 0xc6),local_40,local_3c,local_38,local_34,local_30,local_2c);
  _SetAlwaysChanges__5ThingFUc(*(undefined4 *)(param_1 + 0xc6),1);
  return;
}


// ==== .SetOwner__13ArmControllerFs @ 1007b100 ====

void .debug::_SetOwner__13ArmControllerFs(int param_1,undefined8 param_2)

{
  short sVar1;
  
  *(short *)(param_1 + 0xe4) = (short)param_2;
  for (sVar1 = 0; sVar1 < 9; sVar1 = sVar1 + 1) {
    if (*(int *)(param_1 + 0xa6) != 0) {
                    /* VCALL slot 0x84: DrawInsideLayer | FindClearDirection | FindSurfaceHeight |
                       HandleISpEvent | LoadArtPieces | NilShooter | PrivateBuildCurrentViewMatrix |
                       SaveFontInfo | SetOwner | zSetPointValue */
      FUN_100a3200(*(int *)(param_1 + 0xa6),param_2);
    }
    param_1 = param_1 + 4;
  }
  return;
}


// ==== .DisposeWhip__13ArmControllerFv @ 1007b1b0 ====

void .debug::_DisposeWhip__13ArmControllerFv(int param_1)

{
  char cVar1;
  short sVar2;
  int iVar3;
  
  iVar3 = param_1;
  for (sVar2 = 0; sVar2 < 9; sVar2 = sVar2 + 1) {
    if ((*(int *)(param_1 + 0xa6) != 0) &&
       (cVar1 = _ValidateObjectID__FP9GDCObjects
                          (*(int *)(param_1 + 0xa6),*(undefined2 *)(iVar3 + 0xca)), cVar1 != '\0'))
    {
      _UseThing__5ThingFUc(*(undefined4 *)(param_1 + 0xa6),0);
      if (*(int *)(param_1 + 0xa6) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(*(int *)(param_1 + 0xa6),1);
      }
      *(undefined4 *)(param_1 + 0xa6) = 0;
      *(undefined2 *)(iVar3 + 0xca) = 0xffff;
    }
    param_1 = param_1 + 4;
    iVar3 = iVar3 + 2;
  }
  return;
}


// ==== .StartWhip__13ArmControllerFv @ 1007b2a0 ====

void .debug::_StartWhip__13ArmControllerFv(int param_1)

{
  *(undefined1 *)(param_1 + 0xdc) = 1;
  *(undefined4 *)(param_1 + 0xe0) = 0;
  return;
}


// ==== .ShowWhip__13ArmControllerFv @ 1007b2f0 ====

void .debug::_ShowWhip__13ArmControllerFv(int param_1)

{
  char cVar1;
  short sVar2;
  int iVar3;
  
  cVar1 = _GetVisible__5ThingFv(*(undefined4 *)(param_1 + 0xc));
  if (cVar1 == '\0') {
    _SetVisible__5ThingFUc(*(undefined4 *)(param_1 + 0xc),1);
    iVar3 = param_1;
    for (sVar2 = 0; sVar2 < 9; sVar2 = sVar2 + 1) {
      if ((*(int *)(param_1 + 0xa6) != 0) &&
         (cVar1 = _ValidateObjectID__FP9GDCObjects
                            (*(int *)(param_1 + 0xa6),*(undefined2 *)(iVar3 + 0xca)), cVar1 != '\0')
         ) {
        _SetVisible__5ThingFUc(*(undefined4 *)(param_1 + 0xa6),1);
      }
      param_1 = param_1 + 4;
      iVar3 = iVar3 + 2;
    }
  }
  return;
}


// ==== .HideWhip__13ArmControllerFv @ 1007b3e0 ====

void .debug::_HideWhip__13ArmControllerFv(int param_1)

{
  char cVar1;
  short sVar2;
  int iVar3;
  
  cVar1 = _GetVisible__5ThingFv(*(undefined4 *)(param_1 + 0xc));
  if (cVar1 != '\0') {
    _SetVisible__5ThingFUc(*(undefined4 *)(param_1 + 0xc),0);
    iVar3 = param_1;
    for (sVar2 = 0; sVar2 < 9; sVar2 = sVar2 + 1) {
      if ((*(int *)(param_1 + 0xa6) != 0) &&
         (cVar1 = _ValidateObjectID__FP9GDCObjects
                            (*(int *)(param_1 + 0xa6),*(undefined2 *)(iVar3 + 0xca)), cVar1 != '\0')
         ) {
        _SetVisible__5ThingFUc(*(undefined4 *)(param_1 + 0xa6),0);
      }
      param_1 = param_1 + 4;
      iVar3 = iVar3 + 2;
    }
  }
  return;
}
