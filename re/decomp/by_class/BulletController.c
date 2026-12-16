// ==== .__ct__16BulletControllerFv @ 1006a040 ====

int * .debug::___ct__16BulletControllerFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ControllerFv();
  *param_1 = (int)(ppuVar1 + 0x2cf);
  *(undefined2 *)(param_1 + 1) = 0xc;
  *(undefined1 *)((int)param_1 + 0x12) = 1;
  *(undefined1 *)(param_1 + 0x1e) = 0;
  *(undefined2 *)((int)param_1 + 0x76) = 0x2d;
  *(undefined1 *)((int)param_1 + 0x79) = 0;
  return param_1;
}


// ==== .__dt__16BulletControllerFv @ 1006a0d0 ====

undefined4 * .debug::___dt__16BulletControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2f0c;
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__16BulletControllerFP5Thing @ 1006a170 ====

ulonglong .debug::_PrivateChange__16BulletControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  ulonglong uVar2;
  char cVar3;
  undefined **local_5c;
  undefined2 local_30;
  undefined2 local_2e;
  undefined1 auStack_2c [4];
  float local_28;
  undefined1 auStack_20 [32];
  
  ppuVar1 = &_toc;
  if (*(char *)(param_1 + 0x78) != '\0') {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    FUN_100a3200();
    ppuVar1 = local_5c;
  }
  *(short *)(param_1 + 0x76) = *(short *)(param_1 + 0x76) - (short)ppuVar1[0x19a3];
  uVar2 = _IsInScene__5ThingFv(param_2);
  if (*(char *)(param_1 + 0x79) != '\0') {
    uVar2 = 1;
  }
  _GetPosition__5ThingFP5RwV3d(param_2,auStack_20);
  _World2Tile(auStack_20,&local_30,&local_2e);
  cVar3 = _IsTileOnMap__6GroundFss(ppuVar1[0x19bb],local_30,local_2e);
  if (cVar3 == '\0') {
    *(undefined2 *)(param_1 + 0x76) = 0xffff;
  }
  if (((uVar2 & 0xff) == 0) || (*(short *)(param_1 + 0x76) < 0)) {
    *(undefined2 *)(param_1 + 0x76) = 0x2d;
    *(undefined1 *)(param_1 + 0x79) = 0;
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    FUN_100a3200(param_1,param_2);
  }
  else {
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_2c);
    if (*(float *)ppuVar1[-0x1c4a] < local_28) {
      _SetVisible__5ThingFUc(param_2,1);
    }
    else {
      *(undefined2 *)(param_1 + 0x76) = 0x2d;
      *(undefined1 *)(param_1 + 0x79) = 0;
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(param_1,param_2);
    }
  }
  return uVar2;
}


// ==== .DoMethod__16BulletControllerFUlUl @ 1006a330 ====

void .debug::_DoMethod__16BulletControllerFUlUl(int param_1,undefined4 param_2,int param_3)

{
  float fVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  short sVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  
  puVar2 = PTR_DAT_100ab2a8;
  ppuVar3 = &_toc;
  switch(param_2) {
  case 700:
    FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc));
    break;
  case 0x2bd:
    *(undefined1 *)(param_1 + 0x78) = 0;
    sVar4 = _GetRandomFromSeed(0x1f,param_1 + 0x72);
    dVar5 = (double)(float)((double)*(float *)(puVar2 + 4) *
                           (double)(float)((double)CONCAT44(0x43300000,
                                                            (int)(short)(sVar4 + -0xf) ^ 0x80000000)
                                          - *(double *)ppuVar3[-0x1c4c]));
    sVar4 = _GetRandomFromSeed(*(double *)ppuVar3[-0x1c4c],(double)*(float *)(puVar2 + 4),0x1f,
                               param_1 + 0x72);
    _MoveBy__5ThingFfffUc
              (dVar5,(double)(*(float *)(puVar2 + 4) *
                              (float)((double)CONCAT44(0x43300000,
                                                       (int)(short)(sVar4 + -0xf) ^ 0x80000000) -
                                     *(double *)ppuVar3[-0x1c4c]) + *(float *)(puVar2 + 8)),
               (double)*(float *)(puVar2 + 0xc),*(undefined4 *)(param_1 + 0xc));
    _ImpetusBy__5ThingFfffUc
              ((double)*(float *)puVar2,(double)*(float *)puVar2,(double)*(float *)(puVar2 + 0x10),
               *(undefined4 *)(param_1 + 0xc));
    _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0xc));
    break;
  case 0x2be:
    fVar1 = *(float *)PTR_DAT_100ab2a8;
    *(undefined1 *)(param_1 + 0x78) = 0;
    _MoveBy__5ThingFfffUc
              ((double)fVar1,(double)*(float *)(puVar2 + 0x3c),(double)fVar1,
               *(undefined4 *)(param_1 + 0xc));
    _ImpetusTo__5ThingFfffUc
              ((double)*(float *)puVar2,(double)*(float *)(puVar2 + 0x40),(double)*(float *)puVar2,
               *(undefined4 *)(param_1 + 0xc));
    _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0xc));
    _SetType__5ThingFs(*(undefined4 *)(param_1 + 0xc),0x15);
    break;
  case 0x2bf:
    *(undefined1 *)(param_1 + 0x78) = 0;
    FUN_100a3200(DAT_100b7724,0x3a9a);
    _DoExplode__16BulletControllerFv(param_1);
    break;
  case 0x2c0:
    *(undefined1 *)(param_1 + 0x78) = 0;
    FUN_100a3200(DAT_100b7724,0x3a9b);
    _DoExplode__16BulletControllerFv(param_1);
    break;
  case 0x2c1:
    *(undefined1 *)(param_1 + 0x78) = 0;
    FUN_100a3200(DAT_100b7724,0x3a99);
    _MoveBy__5ThingFfffUc
              ((double)*(float *)puVar2,(double)*(float *)(puVar2 + 8),
               (double)*(float *)(puVar2 + 0x2c),*(undefined4 *)(param_1 + 0xc));
    _ImpetusBy__5ThingFfffUc
              ((double)*(float *)puVar2,(double)*(float *)(puVar2 + 0x30),
               (double)*(float *)(puVar2 + 0x10),*(undefined4 *)(param_1 + 0xc));
    _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0xc));
    break;
  case 0x2c2:
  case 0x2c3:
    *(undefined1 *)(param_1 + 0x78) = 0;
    _DoExplode__16BulletControllerFv(param_1);
    break;
  case 0x2c4:
    *(undefined1 *)(param_1 + 0x78) = 0;
    FUN_100a3200(DAT_100b7724,0x3a99);
    _MoveBy__5ThingFfffUc
              ((double)*(float *)puVar2,(double)*(float *)(puVar2 + 0x34),(double)*(float *)puVar2,
               *(undefined4 *)(param_1 + 0xc));
    _ImpetusBy__5ThingFfffUc
              ((double)*(float *)puVar2,(double)*(float *)(puVar2 + 0x38),
               (double)*(float *)(puVar2 + 0x3c),*(undefined4 *)(param_1 + 0xc));
    _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0xc));
    break;
  case 0x2c5:
    fVar1 = *(float *)PTR_DAT_100ab2a8;
    *(undefined1 *)(param_1 + 0x78) = 1;
    _ImpetusBy__5ThingFfffUc
              ((double)fVar1,(double)*(float *)(puVar2 + 0x1c),(double)*(float *)(puVar2 + 0x20),
               *(undefined4 *)(param_1 + 0xc));
    _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0xc));
    break;
  case 0x2c6:
    *(undefined1 *)(param_1 + 0x78) = 0;
    sVar4 = _GetRandomFromSeed(0x1f,param_1 + 0x72);
    dVar6 = (double)(float)((double)*(float *)(puVar2 + 4) *
                           (double)(float)((double)CONCAT44(0x43300000,
                                                            (int)(short)(sVar4 + -0xf) ^ 0x80000000)
                                          - *(double *)ppuVar3[-0x1c4c]));
    sVar4 = _GetRandomFromSeed(*(double *)ppuVar3[-0x1c4c],(double)*(float *)(puVar2 + 4),0x1f,
                               param_1 + 0x72);
    dVar5 = (double)(float)((double)CONCAT44(0x43300000,(int)(short)(sVar4 + -0xf) ^ 0x80000000) -
                           *(double *)ppuVar3[-0x1c4c]);
    dVar7 = (double)((float)((double)*(float *)(puVar2 + 4) * dVar5) + *(float *)(puVar2 + 8));
    _GetRotation__5ThingFP5RwV3d
              (dVar5,*(double *)ppuVar3[-0x1c4c],(double)*(float *)(puVar2 + 4),
               *(undefined4 *)(param_1 + 0xc),&fStack_40);
    dVar5 = (double)_AddAngle((double)fStack_3c,(double)*(float *)(puVar2 + 0x18));
    _RotateTo__5ThingFfff
              ((double)fStack_40,(double)(float)dVar5,(double)fStack_38,
               *(undefined4 *)(param_1 + 0xc));
    _MoveBy__5ThingFfffUc
              (dVar6,dVar7,(double)*(float *)(puVar2 + 0xc),*(undefined4 *)(param_1 + 0xc));
    _ImpetusBy__5ThingFfffUc
              ((double)*(float *)puVar2,(double)*(float *)puVar2,(double)*(float *)(puVar2 + 0x10),
               *(undefined4 *)(param_1 + 0xc));
    _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0xc));
    break;
  case 0x2c7:
    fVar1 = *(float *)PTR_DAT_100ab2a8;
    *(undefined1 *)(param_1 + 0x78) = 1;
    _ImpetusBy__5ThingFfffUc
              ((double)fVar1,(double)*(float *)(puVar2 + 0x24),(double)*(float *)(puVar2 + 0x28),
               *(undefined4 *)(param_1 + 0xc));
    _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0xc));
    break;
  case 0x2c8:
    *(undefined1 *)(param_1 + 0x78) = 0;
    if (param_3 == 0) {
      _ImpetusBy__5ThingFfffUc
                ((double)*(float *)puVar2,(double)*(float *)puVar2,(double)*(float *)(puVar2 + 0x10)
                 ,*(undefined4 *)(param_1 + 0xc));
    }
    else {
      _ImpetusBy__5ThingFfffUc
                ((double)*(float *)puVar2,(double)*(float *)puVar2,
                 -(double)(*(float *)(puVar2 + 0x14) *
                          (float)((double)CONCAT44(0x43300000,param_3) -
                                 *(double *)(PTR_DAT_100ab2a0 + 8))),*(undefined4 *)(param_1 + 0xc))
      ;
    }
    _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0xc));
    break;
  default:
    _DoMethod__10ControllerFUlUl(param_1);
  }
  return;
}


// ==== .RecycleBullet__16BulletControllerFP5Thing @ 1006a870 ====

void .debug::_RecycleBullet__16BulletControllerFP5Thing(int param_1,undefined8 param_2)

{
  *(undefined1 *)(param_1 + 0x13) = 0;
                    /* VCALL slot 0x84: DrawInsideLayer | FindClearDirection | FindSurfaceHeight |
                       HandleISpEvent | LoadArtPieces | NilShooter | PrivateBuildCurrentViewMatrix |
                       SaveFontInfo | SetOwner | zSetPointValue */
  FUN_100a3200(param_2);
  _SetType__5ThingFs(param_2,0x10);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
  FUN_100a3200(param_2,0x44c);
  _UseThing__5ThingFUc(param_2,0);
  return;
}


// ==== .DoExplode__16BulletControllerFv @ 1006a930 ====

void .debug::_DoExplode__16BulletControllerFv(int param_1)

{
  undefined *puVar1;
  double dVar2;
  
  puVar1 = PTR_DAT_100ab2a8;
  _SetType__5ThingFs(*(undefined4 *)(param_1 + 0xc),0);
  dVar2 = (double)*(float *)puVar1;
  _ImpetusTo__5ThingFfffUc(dVar2,dVar2,dVar2,*(undefined4 *)(param_1 + 0xc));
  return;
}


// ==== .SetDistanceTimer__16BulletControllerFs @ 1006a9d0 ====

void .debug::_SetDistanceTimer__16BulletControllerFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x76) = param_2;
  return;
}
