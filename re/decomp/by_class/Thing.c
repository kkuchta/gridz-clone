// ==== .__ct__5ThingFv @ 10000020 ====

undefined4 * .debug::___ct__5ThingFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  double dVar5;
  
  puVar3 = PTR_DAT_100ab064;
  ppuVar4 = &_toc;
  ___ct__9GDCObjectFv();
  dVar5 = (double)*(float *)(puVar3 + 4);
  *param_1 = ppuVar4 + -0xef6;
  uVar1 = *(undefined4 *)puVar3;
  *(undefined2 *)(param_1 + 1) = 0x87;
  param_1[3] = 0;
  *(undefined1 *)(param_1 + 9) = 0;
  *(undefined1 *)((int)param_1 + 0x25) = 0;
  *(undefined1 *)((int)param_1 + 0x27) = 0;
  *(undefined1 *)(param_1 + 10) = 0;
  *(undefined1 *)((int)param_1 + 0x2a) = 0;
  *(undefined2 *)(param_1 + 0x3c) = 0;
  *(undefined2 *)(param_1 + 6) = 0xffff;
  *(undefined2 *)((int)param_1 + 0x1a) = 0xffff;
  param_1[7] = 0;
  param_1[0x3a] = 0xffffffff;
  param_1[0x3b] = 0xffffffff;
  *(undefined1 *)((int)param_1 + 0x26) = 0;
  *(undefined1 *)((int)param_1 + 0x29) = 1;
  *(undefined2 *)(param_1 + 5) = 10;
  *(undefined2 *)(param_1 + 4) = 0;
  *(undefined2 *)((int)param_1 + 0x12) = 0;
  param_1[8] = 0xffffffff;
  *(undefined2 *)((int)param_1 + 0x16) = 0;
  param_1[0x38] = 0;
  param_1[0x39] = uVar1;
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0xb);
  dVar5 = (double)*(float *)(puVar3 + 4);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0xe);
  dVar5 = (double)*(float *)(puVar3 + 4);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x11);
  dVar5 = (double)*(float *)(puVar3 + 4);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x14);
  dVar5 = (double)*(float *)(puVar3 + 4);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x19);
  dVar5 = (double)*(float *)(puVar3 + 4);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x1c);
  dVar5 = (double)*(float *)(puVar3 + 4);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x1f);
  dVar5 = (double)*(float *)(puVar3 + 4);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x25);
  dVar5 = (double)*(float *)(puVar3 + 4);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x22);
  dVar5 = (double)*(float *)(puVar3 + 4);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x28);
  dVar5 = (double)*(float *)(puVar3 + 8);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x2b);
  dVar5 = (double)*(float *)(puVar3 + 0xc);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x2e);
  _BuildCollisionBox__5ThingFv(param_1);
  uVar1 = *(undefined4 *)(puVar3 + 0x10);
  uVar2 = *(undefined4 *)(puVar3 + 0x14);
  param_1[0x17] = uVar1;
  param_1[0x18] = uVar1;
  param_1[0x37] = uVar2;
  return param_1;
}


// ==== .__dt__5ThingFv @ 10000240 ====

undefined4 * .debug::___dt__5ThingFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100ae7f8;
    if (param_1[3] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[3],1);
      param_1[3] = 0;
    }
    *(undefined2 *)(param_1 + 4) = 0;
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .Init__5ThingFv @ 10000300 ====

void .debug::_Init__5ThingFv(undefined8 param_1)

{
  ulonglong uVar1;
  int local_4c;
  
  if (DAT_100b7664 == 0) {
    uVar1 = FUN_1009c350(0x1c);
    if (uVar1 != 0) {
      ___ct__14Collection_gdcFv();
    }
    DAT_100b7664 = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1,100);
    }
  }
  if (DAT_100b7660 == 0) {
    uVar1 = FUN_1009c350(0x28);
    if (uVar1 != 0) {
      ___ct__17OrderedCollectionFv();
    }
    DAT_100b7660 = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1,0x400);
      _SetSortFunction__17OrderedCollectionFPFll_l(DAT_100b7660,*(undefined4 *)(local_4c + -0x7acc))
      ;
    }
  }
  if (DAT_100b765c == 0) {
    uVar1 = FUN_1009c350(0x1c);
    if (uVar1 != 0) {
      ___ct__14Collection_gdcFv();
    }
    DAT_100b765c = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1,100);
    }
  }
  _UseThing__5ThingFUc(param_1,1);
  return;
}


// ==== .MoveBy__5ThingFfffUc @ 10000460 ====

void .debug::_MoveBy__5ThingFfffUc(longlong param_1)

{
  char in_r7;
  undefined1 auStack_20 [32];
  
  _SetVector(auStack_20);
  if (in_r7 != '\x01') {
    _ComputeRelativeVector__5ThingFP5RwV3d(param_1,auStack_20);
  }
  _RwAddVectorTo__FP5RwV3dP5RwV3d(auStack_20,param_1 + 100);
  return;
}


// ==== .Reset__5ThingFv @ 10000500 ====

void .debug::_Reset__5ThingFv(void)

{
  double dVar1;
  
  dVar1 = (double)*(float *)(PTR_DAT_100ab064 + 4);
  _MoveTo__5ThingFfff(dVar1,dVar1,dVar1);
  return;
}


// ==== .MoveTo__5ThingFfff @ 10000560 ====

void .debug::_MoveTo__5ThingFfff(double param_1,double param_2,double param_3,int param_4)

{
  *(float *)(param_4 + 100) = (float)param_1;
  *(float *)(param_4 + 0x68) = (float)param_2;
  *(float *)(param_4 + 0x6c) = (float)param_3;
  return;
}


// ==== .RotateTo__5ThingFfff @ 100005a0 ====

void .debug::_RotateTo__5ThingFfff(double param_1,double param_2,double param_3,int param_4)

{
  *(float *)(param_4 + 0x70) = (float)param_1;
  *(float *)(param_4 + 0x74) = (float)param_2;
  *(float *)(param_4 + 0x78) = (float)param_3;
  return;
}


// ==== .RotateBy__5ThingFfff @ 100005e0 ====

void .debug::_RotateBy__5ThingFfff
               (undefined8 param_1,undefined8 param_2,undefined8 param_3,int param_4)

{
  double dVar1;
  
  dVar1 = (double)_AddAngle((double)*(float *)(param_4 + 0x70),param_1);
  *(float *)(param_4 + 0x70) = (float)dVar1;
  dVar1 = (double)_AddAngle((double)*(float *)(param_4 + 0x74),param_2);
  *(float *)(param_4 + 0x74) = (float)dVar1;
  dVar1 = (double)_AddAngle((double)*(float *)(param_4 + 0x78),param_3);
  *(float *)(param_4 + 0x78) = (float)dVar1;
  return;
}


// ==== .SetController__5ThingFP10Controller @ 10000690 ====

void .debug::_SetController__5ThingFP10Controller(int param_1,ulonglong param_2)

{
  if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(*(int *)(param_1 + 0xc),1);
  }
  *(int *)(param_1 + 0xc) = (int)param_2;
  if ((param_2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    FUN_100a3200(param_2,param_1);
  }
  return;
}


// ==== .GetType__5ThingFv @ 10000750 ====

undefined2 .debug::_GetType__5ThingFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x10);
}


// ==== .MoveBy__5ThingFUl @ 10000780 ====

void .debug::_MoveBy__5ThingFUl(int param_1,undefined4 param_2)

{
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  
  dVar1 = (double)*(float *)(param_1 + 0x2c);
  dVar6 = (double)*(float *)(param_1 + 0x44);
  dVar5 = (double)*(float *)(param_1 + 0x48);
  dVar4 = (double)*(float *)(param_1 + 0x4c);
  dVar7 = dVar6;
  if ((double)*(float *)(PTR_DAT_100ab064 + 4) != dVar1) {
    dVar7 = (double)(float)(dVar1 * (double)(float)((double)CONCAT44(0x43300000,param_2) -
                                                   *(double *)PTR_DAT_100ab060) +
                           (double)*(float *)(param_1 + 0x44));
    dVar6 = (double)(*(float *)(PTR_DAT_100ab064 + 0x18) *
                    (float)((double)*(float *)(param_1 + 0x44) + dVar7));
  }
  dVar2 = (double)*(float *)(param_1 + 0x30);
  dVar8 = dVar5;
  if ((double)*(float *)(PTR_DAT_100ab064 + 4) != dVar2) {
    dVar8 = (double)(float)(dVar2 * (double)(float)((double)CONCAT44(0x43300000,param_2) -
                                                   *(double *)PTR_DAT_100ab060) +
                           (double)*(float *)(param_1 + 0x48));
    dVar5 = (double)(*(float *)(PTR_DAT_100ab064 + 0x18) *
                    (float)((double)*(float *)(param_1 + 0x48) + dVar8));
  }
  dVar3 = (double)*(float *)(param_1 + 0x34);
  dVar9 = dVar4;
  if ((double)*(float *)(PTR_DAT_100ab064 + 4) != dVar3) {
    dVar9 = (double)(float)(dVar3 * (double)(float)((double)CONCAT44(0x43300000,param_2) -
                                                   *(double *)PTR_DAT_100ab060) +
                           (double)*(float *)(param_1 + 0x4c));
    dVar4 = (double)(*(float *)(PTR_DAT_100ab064 + 0x18) *
                    (float)((double)*(float *)(param_1 + 0x4c) + dVar9));
  }
  if ((double)*(float *)(PTR_DAT_100ab064 + 4) != dVar3 ||
      ((double)*(float *)(PTR_DAT_100ab064 + 4) != dVar2 ||
      (double)*(float *)(PTR_DAT_100ab064 + 4) != dVar1)) {
    dVar1 = *(double *)PTR_DAT_100ab060;
    _MoveBy__5ThingFfffUc
              ((double)(float)(dVar6 * (double)(float)((double)CONCAT44(0x43300000,param_2) - dVar1)
                              ),
               (double)(float)(dVar5 * (double)(float)((double)CONCAT44(0x43300000,param_2) - dVar1)
                              ),
               (double)(float)(dVar4 * (double)(float)((double)CONCAT44(0x43300000,param_2) - dVar1)
                              ),param_1);
    *(undefined4 *)(param_1 + 0x94) = *(undefined4 *)(param_1 + 0x44);
    *(undefined4 *)(param_1 + 0x98) = *(undefined4 *)(param_1 + 0x48);
    *(undefined4 *)(param_1 + 0x9c) = *(undefined4 *)(param_1 + 0x4c);
    *(float *)(param_1 + 0x44) = (float)dVar7;
    *(float *)(param_1 + 0x48) = (float)dVar8;
    *(float *)(param_1 + 0x4c) = (float)dVar9;
  }
  else {
    dVar7 = *(double *)PTR_DAT_100ab060;
    _MoveBy__5ThingFfffUc
              ((double)(*(float *)(param_1 + 0x44) *
                       (float)((double)CONCAT44(0x43300000,param_2) - dVar7)),
               (double)(*(float *)(param_1 + 0x48) *
                       (float)((double)CONCAT44(0x43300000,param_2) - dVar7)),
               (double)(*(float *)(param_1 + 0x4c) *
                       (float)((double)CONCAT44(0x43300000,param_2) - dVar7)),param_1);
  }
  return;
}


// ==== .GetPosition__5ThingFP5RwV3d @ 100009c0 ====

void .debug::_GetPosition__5ThingFP5RwV3d(int param_1,undefined4 *param_2)

{
  *param_2 = *(undefined4 *)(param_1 + 100);
  param_2[1] = *(undefined4 *)(param_1 + 0x68);
  param_2[2] = *(undefined4 *)(param_1 + 0x6c);
  return;
}


// ==== .BuildRotationMatrix__5ThingFP10RwMatrix4dfff @ 10000a10 ====

void .debug::_BuildRotationMatrix__5ThingFP10RwMatrix4dfff(undefined8 param_1,undefined8 param_2)

{
  _BuildRotationMatrix__FP10RwMatrix4dfff(param_2);
  return;
}


// ==== .RotateBy__5ThingFUl @ 10000a80 ====

void .debug::_RotateBy__5ThingFUl(int param_1,undefined4 param_2)

{
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  
  dVar1 = (double)*(float *)(param_1 + 0x38);
  dVar6 = (double)*(float *)(param_1 + 0x50);
  dVar5 = (double)*(float *)(param_1 + 0x54);
  dVar4 = (double)*(float *)(param_1 + 0x58);
  dVar7 = dVar6;
  if ((double)*(float *)(PTR_DAT_100ab064 + 4) != dVar1) {
    dVar7 = (double)(float)(dVar1 * (double)(float)((double)CONCAT44(0x43300000,param_2) -
                                                   *(double *)PTR_DAT_100ab060) +
                           (double)*(float *)(param_1 + 0x50));
    dVar6 = (double)(*(float *)(PTR_DAT_100ab064 + 0x18) *
                    (float)((double)*(float *)(param_1 + 0x50) + dVar7));
  }
  dVar2 = (double)*(float *)(param_1 + 0x3c);
  dVar8 = dVar5;
  if ((double)*(float *)(PTR_DAT_100ab064 + 4) != dVar2) {
    dVar8 = (double)(float)(dVar2 * (double)(float)((double)CONCAT44(0x43300000,param_2) -
                                                   *(double *)PTR_DAT_100ab060) +
                           (double)*(float *)(param_1 + 0x54));
    dVar5 = (double)(*(float *)(PTR_DAT_100ab064 + 0x18) *
                    (float)((double)*(float *)(param_1 + 0x54) + dVar8));
  }
  dVar3 = (double)*(float *)(param_1 + 0x40);
  dVar9 = dVar4;
  if ((double)*(float *)(PTR_DAT_100ab064 + 4) != dVar3) {
    dVar9 = (double)(float)(dVar3 * (double)(float)((double)CONCAT44(0x43300000,param_2) -
                                                   *(double *)PTR_DAT_100ab060) +
                           (double)*(float *)(param_1 + 0x58));
    dVar4 = (double)(*(float *)(PTR_DAT_100ab064 + 0x18) *
                    (float)((double)*(float *)(param_1 + 0x58) + dVar9));
  }
  if ((double)*(float *)(PTR_DAT_100ab064 + 4) != dVar3 ||
      ((double)*(float *)(PTR_DAT_100ab064 + 4) != dVar2 ||
      (double)*(float *)(PTR_DAT_100ab064 + 4) != dVar1)) {
    dVar1 = *(double *)PTR_DAT_100ab060;
    _RotateBy__5ThingFfff
              ((double)(float)(dVar6 * (double)(float)((double)CONCAT44(0x43300000,param_2) - dVar1)
                              ),
               (double)(float)(dVar5 * (double)(float)((double)CONCAT44(0x43300000,param_2) - dVar1)
                              ),
               (double)(float)(dVar4 * (double)(float)((double)CONCAT44(0x43300000,param_2) - dVar1)
                              ),param_1);
    *(float *)(param_1 + 0x50) = (float)dVar7;
    *(float *)(param_1 + 0x54) = (float)dVar8;
    *(float *)(param_1 + 0x58) = (float)dVar9;
  }
  else {
    dVar7 = *(double *)PTR_DAT_100ab060;
    _RotateBy__5ThingFfff
              ((double)(*(float *)(param_1 + 0x50) *
                       (float)((double)CONCAT44(0x43300000,param_2) - dVar7)),
               (double)(*(float *)(param_1 + 0x54) *
                       (float)((double)CONCAT44(0x43300000,param_2) - dVar7)),
               (double)(*(float *)(param_1 + 0x58) *
                       (float)((double)CONCAT44(0x43300000,param_2) - dVar7)),param_1);
  }
  return;
}


// ==== .GetRelativePoint__5ThingFP5RwV3d @ 10000ca0 ====

void .debug::_GetRelativePoint__5ThingFP5RwV3d(int param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  _RwPushScratchMatrix__Fv();
  uVar1 = _RwScratchMatrix__Fv();
  _BuildRotationMatrix__FP10RwMatrix4dfff
            ((double)*(float *)(param_1 + 0x70),(double)*(float *)(param_1 + 0x74),
             (double)*(float *)(param_1 + 0x78));
  _RwTransformPoint__FP5RwV3dP10RwMatrix4d(param_2,uVar1);
  _RwPopScratchMatrix__Fv();
  return;
}


// ==== .GetVelocity__5ThingFP5RwV3d @ 10000d50 ====

void .debug::_GetVelocity__5ThingFP5RwV3d(int param_1,undefined4 *param_2)

{
  *param_2 = *(undefined4 *)(param_1 + 0x44);
  param_2[1] = *(undefined4 *)(param_1 + 0x48);
  param_2[2] = *(undefined4 *)(param_1 + 0x4c);
  return;
}


// ==== .IsClump__5ThingFv @ 10000da0 ====

undefined8 .debug::_IsClump__5ThingFv(void)

{
  return 0;
}


// ==== .IsLight__5ThingFv @ 10000dd0 ====

undefined8 .debug::_IsLight__5ThingFv(void)

{
  return 0;
}


// ==== .IsCamera__5ThingFv @ 10000e00 ====

undefined8 .debug::_IsCamera__5ThingFv(void)

{
  return 0;
}


// ==== .SetVisible__5ThingFUc @ 10000e30 ====

void .debug::_SetVisible__5ThingFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x29) = param_2;
  return;
}


// ==== .GetDistanceTo__5ThingFP5RwV3d @ 10000e60 ====

void .debug::_GetDistanceTo__5ThingFP5RwV3d(longlong param_1,undefined8 param_2)

{
  _GetDistanceTo(param_2,param_1 + 100);
  return;
}


// ==== .GetVisible__5ThingFv @ 10000ec0 ====

undefined1 .debug::_GetVisible__5ThingFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x29);
}


// ==== .GetBoundingBox__5ThingFP5RwV3dP5RwV3d @ 10000ef0 ====

void .debug::_GetBoundingBox__5ThingFP5RwV3dP5RwV3d
               (int param_1,undefined4 *param_2,undefined4 *param_3)

{
  *param_2 = *(undefined4 *)(param_1 + 0xc4);
  param_2[1] = *(undefined4 *)(param_1 + 200);
  param_2[2] = *(undefined4 *)(param_1 + 0xcc);
  *param_3 = *(undefined4 *)(param_1 + 0xd0);
  param_3[1] = *(undefined4 *)(param_1 + 0xd4);
  param_3[2] = *(undefined4 *)(param_1 + 0xd8);
  return;
}


// ==== .CheckForCollisions__5ThingFv @ 10000f60 ====

void .debug::_CheckForCollisions__5ThingFv(void)

{
  int iVar1;
  
  iVar1 = DAT_100b7664;
  if (DAT_100b7664 != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(DAT_100b7664,PTR_PTR_100aa8fc,0);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200(iVar1);
  }
  return;
}


// ==== .CheckChangedThingsForCollisions__5ThingFll @ 10001000 ====

undefined8 .debug::_CheckChangedThingsForCollisions__5ThingFll(int param_1)

{
  short sVar1;
  
  if ((((DAT_100b771c == 0) || (sVar1 = *(short *)(param_1 + 0x10), sVar1 == 0xf)) ||
      (sVar1 == 0x12)) || (sVar1 == 0x19)) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(DAT_100b7660,PTR_PTR_100aa8f4,param_1);
    if (DAT_100b771c == 0) {
      _SetAreaIndex__5ThingFll(param_1,0xffffffffffffffff,0xffffffffffffffff);
    }
    else {
      _RemoveThing__4AreaFP5Thing(DAT_100b771c,param_1);
    }
  }
  else {
    _CheckCollisions__4AreaFP5Thing(DAT_100b771c,param_1);
  }
  return 0;
}


// ==== .CheckThingForCollision__5ThingFll @ 10001100 ====

undefined8 .debug::_CheckThingForCollision__5ThingFll(int param_1,int param_2)

{
  longlong lVar1;
  
  if ((((param_2 != param_1) && (DAT_100b76b0 != 0)) && (*(short *)(param_2 + 6) != -1)) &&
     ((*(short *)(param_1 + 6) != -1 &&
      (lVar1 = _GetCollision__8ColliderFss
                         (DAT_100b76b0,*(undefined2 *)(param_2 + 0x10),
                          *(undefined2 *)(param_1 + 0x10)), lVar1 != 0)))) {
    if ((((*(float *)(param_2 + 0xc4) <= *(float *)(param_1 + 0xd0)) &&
         ((*(float *)(param_1 + 0xc4) <= *(float *)(param_2 + 0xd0) &&
          (*(float *)(param_2 + 0xcc) <= *(float *)(param_1 + 0xd8))))) &&
        (*(float *)(param_1 + 0xcc) <= *(float *)(param_2 + 0xd8))) &&
       ((*(float *)(param_2 + 200) <= *(float *)(param_1 + 0xd4) &&
        (*(float *)(param_1 + 200) <= *(float *)(param_2 + 0xd4))))) {
      FUN_100a3200(param_2,param_1);
    }
  }
  return 0;
}


// ==== .UpdateThings__5ThingFUl @ 10001250 ====

void .debug::_UpdateThings__5ThingFUl(undefined8 param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  _ChangeTime__10ControllerFUl();
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(ppuVar1[0x14a4],ppuVar1[-0x1eb9],param_1);
  return;
}


// ==== .UpdateThing__5ThingFll @ 100012d0 ====

undefined8 .debug::_UpdateThing__5ThingFll(int param_1)

{
  undefined **ppuVar1;
  char cVar3;
  short sVar2;
  
  ppuVar1 = &_toc;
  if ((*(int *)(param_1 + 0xc) == 0) ||
     ((*(char *)(param_1 + 0x26) == '\0' && (*(char *)(param_1 + 0x28) == '\0')))) {
    cVar3 = '\0';
  }
  else {
    ppuVar1 = &_toc;
    cVar3 = _Change__10ControllerFP5Thing(*(int *)(param_1 + 0xc),param_1);
  }
  sVar2 = _GetObjectID__9GDCObjectFv(param_1);
  if (sVar2 != -1) {
    if ((cVar3 != '\0') || (*(char *)(param_1 + 0x25) != '\0')) {
      *(undefined1 *)(param_1 + 0x24) = 1;
      _BuildCollisionBox__5ThingFv(param_1);
      if (ppuVar1[0x14a5] != (undefined *)0x0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200(ppuVar1[0x14a5],param_1);
      }
    }
    sVar2 = *(short *)(param_1 + 0x14) + -1;
    *(short *)(param_1 + 0x14) = sVar2;
    if (sVar2 < 1) {
      *(undefined1 *)(param_1 + 0x26) = 0;
    }
  }
  return 0;
}


// ==== .RenderThings__5ThingFP6CameraUc @ 100013f0 ====

void .debug::_RenderThings__5ThingFP6CameraUc(longlong param_1,char param_2)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  if (param_1 != 0) {
    _RenderInViewThings__6CameraFv();
    if (param_2 != '\0') {
      if (DAT_100b765c != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
        FUN_100a3200(DAT_100b765c,ppuVar1[-0x1eba],param_1);
      }
    }
    if (DAT_100b765c != 0) {
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
      FUN_100a3200();
    }
  }
  return;
}


// ==== .RenderThing__5ThingFll @ 100014c0 ====

undefined8 .debug::_RenderThing__5ThingFll(int param_1)

{
  if (*(char *)(param_1 + 0x29) != '\0') {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200();
  }
  return 0;
}


// ==== .RotateTo__5ThingFP5Thing @ 10001530 ====

void .debug::_RotateTo__5ThingFP5Thing(int param_1,int param_2)

{
  *(undefined4 *)(param_1 + 0x70) = *(undefined4 *)(param_2 + 0x70);
  *(undefined4 *)(param_1 + 0x74) = *(undefined4 *)(param_2 + 0x74);
  *(undefined4 *)(param_1 + 0x78) = *(undefined4 *)(param_2 + 0x78);
  return;
}


// ==== .InitThings__5ThingFv @ 10001580 ====

void .debug::_InitThings__5ThingFv(void)

{
  return;
}


// ==== .BuildCollisionBox__5ThingFv @ 100015b0 ====

void .debug::_BuildCollisionBox__5ThingFv(int param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  undefined *puVar4;
  undefined **ppuVar5;
  float local_60;
  float local_5c;
  float local_58;
  undefined1 auStack_50 [80];
  
  ppuVar5 = &_toc;
  fVar1 = *(float *)(PTR_DAT_100ab064 + 4);
  if (((fVar1 == *(float *)(param_1 + 0xa0)) && (fVar1 == *(float *)(param_1 + 0xa4))) &&
     (fVar1 == *(float *)(param_1 + 0xa8))) {
    fVar1 = *(float *)(param_1 + 100);
    fVar2 = *(float *)(param_1 + 0x68);
    fVar3 = *(float *)(param_1 + 0x6c);
  }
  else {
    ppuVar5 = &_toc;
    _BuildRotationMatrix__FP10RwMatrix4dfff
              ((double)*(float *)(param_1 + 0x70),(double)*(float *)(param_1 + 0x74),
               (double)*(float *)(param_1 + 0x78),auStack_50);
    _RwTransformPointTo__FP5RwV3dP10RwMatrix4dP5RwV3d(param_1 + 0xa0,auStack_50,&local_60);
    fVar1 = local_60 + *(float *)(param_1 + 100);
    fVar2 = local_5c + *(float *)(param_1 + 0x68);
    fVar3 = local_58 + *(float *)(param_1 + 0x6c);
  }
  *(float *)(param_1 + 0xc4) = fVar1 + *(float *)(param_1 + 0xac);
  *(float *)(param_1 + 200) = fVar2 + *(float *)(param_1 + 0xb0);
  *(float *)(param_1 + 0xcc) = fVar3 + *(float *)(param_1 + 0xb4);
  *(float *)(param_1 + 0xd0) = fVar1 + *(float *)(param_1 + 0xb8);
  *(float *)(param_1 + 0xd4) = fVar2 + *(float *)(param_1 + 0xbc);
  *(float *)(param_1 + 0xd8) = fVar3 + *(float *)(param_1 + 0xc0);
  puVar4 = ppuVar5[0x14d3];
  if (puVar4 != (undefined *)0x0) {
    if (*(short *)(param_1 + 0x10) < 0x10) {
      _RemoveThing__4AreaFP5Thing(puVar4,param_1);
    }
    else {
      _ChangeAreas__4AreaFP5Thing(puVar4,param_1);
    }
  }
  return;
}


// ==== .Camera_Thing__5ThingFP5ThingP5Thing @ 10001720 ====

undefined8 .debug::_Camera_Thing__5ThingFP5ThingP5Thing(undefined8 param_1,int param_2)

{
  if (param_2 != 0) {
    *(undefined1 *)(param_2 + 0x26) = 1;
    *(undefined2 *)(param_2 + 0x14) = 10;
  }
  return 1;
}


// ==== .GetRotation__5ThingFP5RwV3d @ 10001780 ====

void .debug::_GetRotation__5ThingFP5RwV3d(int param_1,undefined4 *param_2)

{
  *param_2 = *(undefined4 *)(param_1 + 0x70);
  param_2[1] = *(undefined4 *)(param_1 + 0x74);
  param_2[2] = *(undefined4 *)(param_1 + 0x78);
  return;
}


// ==== .AddToScene__5ThingFP6Camera @ 100017d0 ====

void .debug::_AddToScene__5ThingFP6Camera(void)

{
  return;
}


// ==== .ChangeFrame__5ThingFUl @ 10001810 ====

undefined8 .debug::_ChangeFrame__5ThingFUl(void)

{
  return 0;
}


// ==== .Project__5ThingFP6Camera @ 10001850 ====

void .debug::_Project__5ThingFP6Camera(void)

{
  return;
}


// ==== .ProjectedZSort__5ThingFll @ 10001880 ====

ulonglong .debug::_ProjectedZSort__5ThingFll(int param_1)

{
  ulonglong uVar1;
  
  uVar1 = 0;
  if (param_1 != 0) {
    uVar1 = ((ulonglong)
             (uint)(int)(*(float *)(PTR_DAT_100ab064 + 0x20) * *(float *)(param_1 + 0x84)) +
             0x40000001 & 0xffffffff) >> 0xe & 0x7ff;
  }
  return uVar1;
}


// ==== .IsInScene__5ThingFv @ 100018f0 ====

undefined8 .debug::_IsInScene__5ThingFv(int param_1)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if ((0 < *(short *)(param_1 + 0x14)) || (*(char *)(param_1 + 0x26) != '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}


// ==== .ImpetusBy__5ThingFfffUc @ 10001940 ====

void .debug::_ImpetusBy__5ThingFfffUc(int param_1)

{
  char in_r7;
  undefined1 auStack_20 [32];
  
  _SetVector(auStack_20);
  if (in_r7 != '\x01') {
    _ComputeRelativeVector__5ThingFP5RwV3d(param_1,auStack_20);
  }
  _RwAddVectorTo__FP5RwV3dP5RwV3d(auStack_20,param_1 + 0x44);
  _LimitVector((double)*(float *)(param_1 + 0x5c),param_1 + 0x44);
  return;
}


// ==== .ComputeRelativeVector__5ThingFP5RwV3d @ 100019f0 ====

void .debug::_ComputeRelativeVector__5ThingFP5RwV3d(int param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  _RwPushScratchMatrix__Fv();
  uVar1 = _RwScratchMatrix__Fv();
  _BuildRotationMatrix__FP10RwMatrix4dfff
            ((double)*(float *)(param_1 + 0x70),(double)*(float *)(param_1 + 0x74),
             (double)*(float *)(param_1 + 0x78));
  _RwTransformPoint__FP5RwV3dP10RwMatrix4d(param_2,uVar1);
  _RwPopScratchMatrix__Fv();
  return;
}


// ==== .ImpetusTo__5ThingFfffUc @ 10001ab0 ====

void .debug::_ImpetusTo__5ThingFfffUc(int param_1)

{
  char in_r7;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  _SetVector(&local_20);
  if (in_r7 != '\x01') {
    _ComputeRelativeVector__5ThingFP5RwV3d(param_1,&local_20);
  }
  *(undefined4 *)(param_1 + 0x44) = local_20;
  *(undefined4 *)(param_1 + 0x48) = local_1c;
  *(undefined4 *)(param_1 + 0x4c) = local_18;
  _LimitVector((double)*(float *)(param_1 + 0x5c),param_1 + 0x44);
  return;
}


// ==== .DrawDebugInfo__5ThingFP6Window @ 10001b60 ====

void .debug::_DrawDebugInfo__5ThingFP6Window(int param_1,undefined8 param_2)

{
  undefined4 local_12c;
  undefined1 auStack_110 [272];
  
  _DrawDebugString__6WindowFPc(param_2,s_Thing_Info__100ae85c);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 100) >> 0x20);
  FUN_100a05e0(auStack_110,0x100ae868,s_X_Position_100ae874,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 100) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x68) >> 0x20);
  FUN_100a05e0(auStack_110,0x100ae868,s_Y_Position_100ae87f,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x68) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x6c) >> 0x20);
  FUN_100a05e0(auStack_110,0x100ae868,s_Z_Position_100ae88a,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x6c) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x84) >> 0x20);
  FUN_100a05e0(auStack_110,0x100ae868,s_Z_Translated_100ae895,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x84) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(*(int *)(param_1 + 0xc),param_2);
  }
  return;
}


// ==== .GetRotationMomentum__5ThingFP5RwV3d @ 10001ce0 ====

void .debug::_GetRotationMomentum__5ThingFP5RwV3d(int param_1,undefined4 *param_2)

{
  *param_2 = *(undefined4 *)(param_1 + 0x50);
  param_2[1] = *(undefined4 *)(param_1 + 0x54);
  param_2[2] = *(undefined4 *)(param_1 + 0x58);
  return;
}


// ==== .BuildScene__5ThingFP6Camera @ 10001d40 ====

void .debug::_BuildScene__5ThingFP6Camera(undefined8 param_1)

{
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(DAT_100b7660,PTR_PTR_100aa8e4,param_1);
  return;
}


// ==== .CheckAddToScene__5ThingFll @ 10001db0 ====

undefined8 .debug::_CheckAddToScene__5ThingFll(int param_1,undefined8 param_2)

{
  int local_3c;
  
  if ((*(char *)(param_1 + 0x27) != '\0') || (*(char *)(param_1 + 0x26) != '\0')) {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
    FUN_100a3200(param_1,param_2);
    if (*(short *)(param_1 + 0x10) == 2) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200(*(undefined4 *)(local_3c + 0x528c),param_1);
    }
    else {
      _AddToView__6CameraFP5Thing(param_2,param_1);
    }
  }
  return 0;
}


// ==== .UseThing__5ThingFUc @ 10001e90 ====

void .debug::_UseThing__5ThingFUc(int param_1,ulonglong param_2)

{
  short sVar1;
  
  if ((param_2 & 0xff) == 0) {
    if (*(int *)(param_1 + 0x20) != -1) {
      if (DAT_100b771c != 0) {
        _RemoveThing__4AreaFP5Thing(DAT_100b771c,param_1);
      }
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b7660,*(undefined4 *)(param_1 + 0x20));
      *(undefined4 *)(param_1 + 0x20) = 0xffffffff;
    }
    if (*(int *)(param_1 + 0xe0) != 0) {
      _UseThing__5ThingFUc(*(int *)(param_1 + 0xe0),0);
    }
  }
  else if ((*(int *)(param_1 + 0x20) == -1) && (*(short *)(param_1 + 0x12) != -1)) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    sVar1 = FUN_100a3200(DAT_100b7660,param_1);
    *(int *)(param_1 + 0x20) = (int)sVar1;
  }
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
  FUN_100a3200(param_1,param_2);
  return;
}


// ==== .PrioritySort__5ThingFll @ 10001fb0 ====

longlong .debug::_PrioritySort__5ThingFll(int param_1,int param_2)

{
  return (longlong)(int)*(short *)(param_1 + 0x12) * (longlong)(param_2 >> 2);
}


// ==== .SetType__5ThingFs @ 10001ff0 ====

void .debug::_SetType__5ThingFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x10) = param_2;
  return;
}


// ==== .PrivateUseThing__5ThingFUc @ 10002020 ====

void .debug::_PrivateUseThing__5ThingFUc(void)

{
  return;
}


// ==== .SetAlwaysInScene__5ThingFUc @ 10002060 ====

void .debug::_SetAlwaysInScene__5ThingFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x27) = param_2;
  return;
}


// ==== .SetAlwaysUpdates__5ThingFUc @ 100020a0 ====

void .debug::_SetAlwaysUpdates__5ThingFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x28) = param_2;
  return;
}


// ==== .DoClick__5ThingFv @ 100020e0 ====

undefined2 .debug::_DoClick__5ThingFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x16);
}


// ==== .IsClickable__5ThingFv @ 10002110 ====

undefined1 .debug::_IsClickable__5ThingFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x2a);
}


// ==== .SetCommand__5ThingFs @ 10002140 ====

void .debug::_SetCommand__5ThingFs(int param_1,short param_2)

{
  *(short *)(param_1 + 0x16) = param_2;
  if (param_2 == 0) {
    *(undefined1 *)(param_1 + 0x2a) = 0;
    return;
  }
  *(undefined1 *)(param_1 + 0x2a) = 1;
  return;
}


// ==== .CheckState__5ThingFs @ 10002190 ====

void .debug::_CheckState__5ThingFs(int param_1)

{
  if (*(int *)(param_1 + 0xc) != 0) {
    _CheckState__10ControllerFs();
  }
  return;
}


// ==== .DisposeInUseThings__5ThingFv @ 100021f0 ====

void .debug::_DisposeInUseThings__5ThingFv(void)

{
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(DAT_100b7660,PTR_PTR_100aa8e0,0);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
  FUN_100a3200();
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
  FUN_100a3200();
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
  FUN_100a3200();
  return;
}


// ==== .GetMaxRotation__5ThingFv @ 100022b0 ====

double .debug::_GetMaxRotation__5ThingFv(int param_1)

{
  return (double)*(float *)(param_1 + 0x60);
}


// ==== .GetBulletCount__5ThingFv @ 100022f0 ====

undefined2 .debug::_GetBulletCount__5ThingFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x18);
}


// ==== .ChangeBulletCount__5ThingFs @ 10002330 ====

void .debug::_ChangeBulletCount__5ThingFs(int param_1,short param_2)

{
  if (*(short *)(param_1 + 0x18) == -1) {
    if (param_2 == 999) {
      *(undefined2 *)(param_1 + 0x18) = 0;
      return;
    }
    return;
  }
  if (param_2 == -999) {
    *(undefined2 *)(param_1 + 0x18) = 0xffff;
    return;
  }
  if ((param_2 < 0) && ((int)*(short *)(param_1 + 0x18) < -(int)param_2)) {
    *(undefined2 *)(param_1 + 0x18) = 0;
    return;
  }
  *(short *)(param_1 + 0x18) = *(short *)(param_1 + 0x18) + param_2;
  return;
}


// ==== .SetBLLnFUROffsets__5ThingF5RwV3d5RwV3d @ 100023d0 ====

void .debug::_SetBLLnFUROffsets__5ThingF5RwV3d5RwV3d
               (longlong param_1,float param_2,float param_3,float param_4,float param_5,
               float param_6,float param_7)

{
  char cVar1;
  double dVar2;
  undefined4 uStack0000001c;
  float fStack00000020;
  float fStack00000024;
  undefined4 uStack00000028;
  float fStack0000002c;
  float fStack00000030;
  undefined1 auStack_20 [32];
  
  dVar2 = (double)*(float *)(PTR_DAT_100ab064 + 4);
  uStack0000001c = param_2;
  fStack00000020 = param_3;
  fStack00000024 = param_4;
  uStack00000028 = param_5;
  fStack0000002c = param_6;
  fStack00000030 = param_7;
  _SetVector(dVar2,dVar2,dVar2,auStack_20);
  cVar1 = _RwEqualPoint(&uStack0000001c,auStack_20);
  if (cVar1 == '\0') {
    _SetVector(-(double)uStack0000001c,-(double)fStack00000020,-(double)fStack00000024,
               param_1 + 0xac);
  }
  cVar1 = _RwEqualPoint(&uStack00000028,auStack_20);
  if (cVar1 == '\0') {
    _SetVector((double)uStack00000028,(double)fStack0000002c,(double)fStack00000030,param_1 + 0xb8);
  }
  return;
}


// ==== .GetController__5ThingFv @ 100024e0 ====

undefined4 .debug::_GetController__5ThingFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0xc);
}


// ==== .IsActive__5ThingFv @ 10002520 ====

ulonglong .debug::_IsActive__5ThingFv(int param_1)

{
  return ((-(ulonglong)*(uint *)(param_1 + 0x20) - 1 | (ulonglong)*(uint *)(param_1 + 0x20) + 1) &
         0xffffffff) >> 0x1f;
}


// ==== .GetPriorPosition__5ThingFP5RwV3d @ 10002560 ====

void .debug::_GetPriorPosition__5ThingFP5RwV3d(int param_1,undefined4 *param_2)

{
  *param_2 = *(undefined4 *)(param_1 + 0x88);
  param_2[1] = *(undefined4 *)(param_1 + 0x8c);
  param_2[2] = *(undefined4 *)(param_1 + 0x90);
  return;
}


// ==== .SetPriorPosition__5ThingFP5RwV3d @ 100025b0 ====

void .debug::_SetPriorPosition__5ThingFP5RwV3d(int param_1,undefined4 *param_2)

{
  *(undefined4 *)(param_1 + 0x88) = *param_2;
  *(undefined4 *)(param_1 + 0x8c) = param_2[1];
  *(undefined4 *)(param_1 + 0x90) = param_2[2];
  return;
}


// ==== .GetMissileCount__5ThingFv @ 10002600 ====

undefined2 .debug::_GetMissileCount__5ThingFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x1a);
}


// ==== .ChangeMissileCount__5ThingFs @ 10002640 ====

void .debug::_ChangeMissileCount__5ThingFs(int param_1,short param_2)

{
  if (*(short *)(param_1 + 0x1a) == -1) {
    if (param_2 == 999) {
      *(undefined2 *)(param_1 + 0x1a) = 0;
      return;
    }
    return;
  }
  if (param_2 == -999) {
    *(undefined2 *)(param_1 + 0x1a) = 0xffff;
    return;
  }
  if ((param_2 < 0) && ((int)*(short *)(param_1 + 0x1a) < -(int)param_2)) {
    *(undefined2 *)(param_1 + 0x1a) = 0;
    return;
  }
  *(short *)(param_1 + 0x1a) = *(short *)(param_1 + 0x1a) + param_2;
  return;
}


// ==== .GetPointValue__5ThingFv @ 100026e0 ====

undefined4 .debug::_GetPointValue__5ThingFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x1c);
}


// ==== .SetPointValue__5ThingFl @ 10002720 ====

void .debug::_SetPointValue__5ThingFl(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x1c) = param_2;
  return;
}


// ==== .ChangePointValue__5ThingFl @ 10002760 ====

void .debug::_ChangePointValue__5ThingFl(int param_1,int param_2)

{
  *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + param_2;
  return;
}


// ==== .WriteTheThing__5ThingFP13WorldItemList @ 100027a0 ====

undefined8 .debug::_WriteTheThing__5ThingFP13WorldItemList(void)

{
  return 0;
}


// ==== .GetMass__5ThingFv @ 100027f0 ====

double .debug::_GetMass__5ThingFv(int param_1)

{
  return (double)*(float *)(param_1 + 0xe4);
}


// ==== .GetCommand__5ThingFv @ 10002820 ====

undefined2 .debug::_GetCommand__5ThingFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x16);
}


// ==== .GetAreaIndex__5ThingFPlPl @ 10002850 ====

void .debug::_GetAreaIndex__5ThingFPlPl(int param_1,undefined4 *param_2,undefined4 *param_3)

{
  *param_2 = *(undefined4 *)(param_1 + 0xe8);
  *param_3 = *(undefined4 *)(param_1 + 0xec);
  return;
}


// ==== .SetAreaIndex__5ThingFll @ 10002890 ====

void .debug::_SetAreaIndex__5ThingFll(int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + 0xe8) = param_2;
  *(undefined4 *)(param_1 + 0xec) = param_3;
  return;
}


// ==== .SetPriority__5ThingFs @ 100028d0 ====

void .debug::_SetPriority__5ThingFs(int param_1,undefined2 param_2)

{
  short sVar1;
  
  *(undefined2 *)(param_1 + 0x12) = param_2;
  if (*(int *)(param_1 + 0x20) != -1) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    FUN_100a3200();
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    sVar1 = FUN_100a3200(DAT_100b7660,param_1);
    *(int *)(param_1 + 0x20) = (int)sVar1;
  }
  return;
}


// ==== .GetPriorVelocity__5ThingFP5RwV3d @ 10002970 ====

void .debug::_GetPriorVelocity__5ThingFP5RwV3d(int param_1,undefined4 *param_2)

{
  *param_2 = *(undefined4 *)(param_1 + 0x94);
  param_2[1] = *(undefined4 *)(param_1 + 0x98);
  param_2[2] = *(undefined4 *)(param_1 + 0x9c);
  return;
}


// ==== .SetAlwaysChanges__5ThingFUc @ 100029c0 ====

void .debug::_SetAlwaysChanges__5ThingFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x25) = param_2;
  return;
}


// ==== .GetHelpStringID__5ThingFv @ 10002a00 ====

undefined2 .debug::_GetHelpStringID__5ThingFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0xf0);
}


// ==== .SetHelpStringID__5ThingFs @ 10002a40 ====

void .debug::_SetHelpStringID__5ThingFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0xf0) = param_2;
  return;
}


// ==== .GetInUseThings__5ThingFv @ 10002a80 ====

undefined4 .debug::_GetInUseThings__5ThingFv(void)

{
  return DAT_100b7660;
}


// ==== .AngleToTarget__5ThingFP5Thing @ 10002ac0 ====

void .debug::_AngleToTarget__5ThingFP5Thing(longlong param_1,undefined8 param_2)

{
  undefined1 auStack_20 [32];
  
  _GetPosition__5ThingFP5RwV3d(param_2,auStack_20);
  _AngleToTarget(param_1 + 100,auStack_20);
  return;
}


// ==== .GetDistanceTo__5ThingFP5Thing @ 10002b40 ====

void .debug::_GetDistanceTo__5ThingFP5Thing(longlong param_1,undefined8 param_2)

{
  undefined1 auStack_20 [32];
  
  _GetPosition__5ThingFP5RwV3d(param_2,auStack_20);
  _GetDistanceTo(auStack_20,param_1 + 100);
  return;
}


// ==== .RotateByY__5ThingFf @ 10002bc0 ====

void .debug::_RotateByY__5ThingFf(undefined8 param_1,int param_2)

{
  double dVar1;
  
  dVar1 = (double)_AddAngle((double)*(float *)(param_2 + 0x74),param_1);
  *(float *)(param_2 + 0x74) = (float)dVar1;
  return;
}


// ==== .GetRotationY__5ThingFv @ 10002c30 ====

double .debug::_GetRotationY__5ThingFv(int param_1)

{
  return (double)*(float *)(param_1 + 0x74);
}


// ==== .MoveTo__5ThingFP5Thing @ 10002c70 ====

void .debug::_MoveTo__5ThingFP5Thing(int param_1,int param_2)

{
  *(undefined4 *)(param_1 + 100) = *(undefined4 *)(param_2 + 100);
  *(undefined4 *)(param_1 + 0x68) = *(undefined4 *)(param_2 + 0x68);
  *(undefined4 *)(param_1 + 0x6c) = *(undefined4 *)(param_2 + 0x6c);
  return;
}


// ==== .RotateToY__5ThingFf @ 10002cc0 ====

void .debug::_RotateToY__5ThingFf(double param_1,int param_2)

{
  *(float *)(param_2 + 0x74) = (float)param_1;
  return;
}


// ==== .MoveByZ__5ThingFfUc @ 10002cf0 ====

void .debug::_MoveByZ__5ThingFfUc(undefined8 param_1)

{
  _MoveBy__5ThingFfffUc
            ((double)*(float *)(PTR_DAT_100ab064 + 4),(double)*(float *)(PTR_DAT_100ab064 + 4),
             param_1);
  return;
}


// ==== .SetPriorPosition__5ThingFv @ 10002d50 ====

void .debug::_SetPriorPosition__5ThingFv(int param_1)

{
  *(undefined4 *)(param_1 + 0x88) = *(undefined4 *)(param_1 + 100);
  *(undefined4 *)(param_1 + 0x8c) = *(undefined4 *)(param_1 + 0x68);
  *(undefined4 *)(param_1 + 0x90) = *(undefined4 *)(param_1 + 0x6c);
  return;
}


// ==== .GetInUseIndex__5ThingFv @ 10002da0 ====

undefined4 .debug::_GetInUseIndex__5ThingFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x20);
}


// ==== .GetHeightAtPosition__5ThingFP5RwV3d @ 10002de0 ====

double .debug::_GetHeightAtPosition__5ThingFP5RwV3d(void)

{
  return (double)*(float *)(PTR_DAT_100ab064 + 4);
}


// ==== .GetField__5ThingFv @ 10002e30 ====

undefined8 .debug::_GetField__5ThingFv(void)

{
  return 0xffffffffffffffff;
}


// ==== .InitFromFile__5ThingFPc @ 10002e60 ====

void .debug::_InitFromFile__5ThingFPc(void)

{
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200();
  return;
}


// ==== .InitFromFile__5ThingFs @ 10002ec0 ====

void .debug::_InitFromFile__5ThingFs(void)

{
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200();
  return;
}


// ==== .AddToSceneAGL__5ThingFP6Camera @ 10002f20 ====

void .debug::_AddToSceneAGL__5ThingFP6Camera(void)

{
  return;
}
