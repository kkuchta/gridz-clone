// ==== .__ct__16FlailPieceSpriteFv @ 1008af90 ====

undefined4 * .debug::___ct__16FlailPieceSpriteFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  
  puVar2 = PTR_DAT_100ab414;
  ppuVar3 = &_toc;
  ___ct__11PieceSpriteFv();
  uVar1 = *(undefined4 *)puVar2;
  *param_1 = ppuVar3 + 0xb02;
  *(undefined4 *)((int)param_1 + 0x14e) = uVar1;
  *(undefined4 *)((int)param_1 + 0x152) = uVar1;
  *(undefined2 *)((int)param_1 + 0x156) = 0;
  *(undefined2 *)(param_1 + 0x56) = 0;
  *(undefined1 *)((int)param_1 + 0x15a) = 0;
  *(undefined1 *)((int)param_1 + 0x15b) = 0;
  *(undefined1 *)(param_1 + 0x57) = 0;
  *(undefined1 *)((int)param_1 + 0x15d) = 0;
  return param_1;
}


// ==== .__dt__16FlailPieceSpriteFv @ 1008b030 ====

undefined4 * .debug::___dt__16FlailPieceSpriteFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4fd8;
    ___dt__11PieceSpriteFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__16FlailPieceSpriteFP9WorldItem @ 1008b0d0 ====

longlong .debug::_MakeObject__16FlailPieceSpriteFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x15e);
  if (lVar1 != 0) {
    ___ct__16FlailPieceSpriteFv();
  }
  return lVar1;
}


// ==== .AddToScene__16FlailPieceSpriteFP6Camera @ 1008b150 ====

void .debug::_AddToScene__16FlailPieceSpriteFP6Camera(int param_1,undefined8 param_2)

{
  int iVar1;
  char cVar4;
  undefined8 uVar2;
  ulonglong uVar3;
  double dVar5;
  int local_7c;
  undefined1 local_50 [4];
  undefined1 local_4c [2];
  undefined1 local_4a [10];
  undefined2 local_40;
  undefined2 local_3e;
  undefined2 local_3c;
  undefined2 local_3a;
  longlong local_38;
  longlong local_30;
  
  if (DAT_100b8abc != 0) {
                    /* VCALL slot 0xb0: IsLocationVisible | Show | StartGame */
    cVar4 = FUN_100a3200((double)*(float *)(param_1 + 100),(double)*(float *)(param_1 + 0x6c));
    if ((cVar4 != '\0') && (*(int *)(param_1 + 0xf2) != 0)) {
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
      uVar2 = FUN_100a3200(param_2);
      iVar1 = local_7c;
      dVar5 = (double)_GetScale__6CameraFf((double)*(float *)(param_1 + 0x84),param_2);
      if ((double)**(float **)(iVar1 + -0x6fbc) < dVar5) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(uVar2,local_50);
        local_38 = (longlong)
                   (int)((double)(*(float *)(param_1 + 0x7c) * *(float *)(local_7c + 0x5394)) /
                        dVar5);
        local_30 = (longlong)
                   (int)((double)(*(float *)(param_1 + 0x80) * *(float *)(local_7c + 0x5390)) /
                        dVar5);
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
        uVar3 = FUN_100a3200(uVar2,*(undefined2 *)(param_1 + 0xfc));
        *(int *)(param_1 + 0xf8) = (int)uVar3;
        if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
          FUN_100a3200(uVar3,local_4a,local_4c);
          if ((*(char *)(param_1 + 0x14a) != '\0') && (*(int *)(local_7c + 0x66fc) != 0)) {
            local_40 = *(undefined2 *)(param_1 + 0x10c);
            local_3e = *(undefined2 *)(param_1 + 0x10e);
            local_3c = *(undefined2 *)(param_1 + 0x110);
            local_3a = *(undefined2 *)(param_1 + 0x112);
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
            FUN_100a3200(dVar5,*(int *)(local_7c + 0x66fc),*(undefined4 *)(param_1 + 0xf8),
                         *(undefined2 *)(param_1 + 0xf6),(undefined2 *)(local_7c + 0x66f8),
                         *(undefined2 *)(local_7c + 0x66f8),*(undefined1 *)(param_1 + 0x116),
                         *(undefined1 *)(param_1 + 0x117),0x11);
          }
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
          FUN_100a3200(dVar5,*(undefined4 *)(local_7c + 0x6704),*(undefined4 *)(param_1 + 0xf8),0x24
                      );
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
          FUN_100a3200(dVar5,*(undefined4 *)(param_1 + 0xf2),*(undefined4 *)(param_1 + 0xf8),
                       *(undefined2 *)(param_1 + 0xf6));
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
          FUN_100a3200(*(undefined4 *)(local_7c + 0x5350),param_1,param_1 + 0x10c);
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
          FUN_100a3200(dVar5,*(undefined4 *)(local_7c + 0x6700),*(undefined4 *)(param_1 + 0xf8),0x24
                      );
        }
      }
    }
  }
  return;
}


// ==== .RotateBlades__16FlailPieceSpriteFf @ 1008b480 ====

void .debug::_RotateBlades__16FlailPieceSpriteFf
               (undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4)

{
  undefined **ppuVar1;
  double dVar2;
  undefined1 local_20 [32];
  
  ppuVar1 = &_toc;
  dVar2 = (double)_AddAngle((double)*(float *)(param_2 + 0x14e),param_1);
  *(float *)(param_2 + 0x14e) = (float)dVar2;
  _ChangeFrame__9AnimWorldFPsfsPUcPUc
            ((double)(float)dVar2,ppuVar1[0x19c1],local_20,param_4,0,param_2 + 0x15a,param_2 + 0x15b
            );
  *(undefined2 *)(param_2 + 0x156) = 0;
  return;
}


// ==== .RotateFlail__16FlailPieceSpriteFf @ 1008b530 ====

double .debug::_RotateFlail__16FlailPieceSpriteFf
                 (undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4)

{
  undefined **ppuVar1;
  double dVar2;
  undefined1 local_20 [32];
  
  ppuVar1 = &_toc;
  dVar2 = (double)_AddAngle((double)*(float *)(param_2 + 0x152),param_1);
  *(float *)(param_2 + 0x152) = (float)dVar2;
  _ChangeFrame__9AnimWorldFPsfsPUcPUc
            ((double)(float)dVar2,ppuVar1[0x19c0],local_20,param_4,0,param_2 + 0x15c,param_2 + 0x15d
            );
  *(undefined2 *)(param_2 + 0x158) = 0;
  return (double)*(float *)(param_2 + 0x152);
}


// ==== .InitFlailImages__16FlailPieceSpriteFv @ 1008b5e0 ====

void .debug::_InitFlailImages__16FlailPieceSpriteFv(void)

{
  undefined **ppuVar1;
  undefined *puVar2;
  
  ppuVar1 = &_toc;
  puVar2 = (undefined *)_GetMultiWorld__10MultiWorldFPc(s_HeloBlades_PICR_100b506c);
  ppuVar1[0x19c1] = puVar2;
  puVar2 = (undefined *)_GetMultiWorld__10MultiWorldFPc(s_Hacker5Chain_PICR_100b507c);
  ppuVar1[0x19c0] = puVar2;
  return;
}
