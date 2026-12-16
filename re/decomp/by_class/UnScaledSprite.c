// ==== .__ct__14UnScaledSpriteFv @ 10098860 ====

undefined4 * .debug::___ct__14UnScaledSpriteFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10Sprite_gdcFv();
  *param_1 = ppuVar1 + 0xe46;
  *(undefined2 *)(param_1 + 1) = 0x9d;
  *(undefined2 *)((int)param_1 + 0x10a) = 0x11;
  return param_1;
}


// ==== .__dt__14UnScaledSpriteFv @ 100988e0 ====

undefined4 * .debug::___dt__14UnScaledSpriteFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = s_Skip_Screen_Select_Dialog_Screen_100b5cb3 + 0x35;
    ___dt__10Sprite_gdcFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .AddToScene__14UnScaledSpriteFP6Camera @ 10098970 ====

void .debug::_AddToScene__14UnScaledSpriteFP6Camera(int param_1,undefined8 param_2)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  double dVar6;
  int local_6c;
  undefined1 local_40 [2];
  short sStack_3e;
  undefined1 local_3c [2];
  undefined1 local_3a [58];
  
  puVar3 = PTR_DAT_100ab488;
  if (*(int *)(param_1 + 0xf2) != 0) {
    dVar6 = (double)_GetScale__6CameraFf((double)*(float *)(param_1 + 0x84),param_2);
    if ((double)*(float *)puVar3 < dVar6) {
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
      uVar4 = FUN_100a3200(param_2);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(uVar4,local_40);
      fVar1 = *(float *)(param_1 + 0x7c);
      fVar2 = *(float *)(local_6c + 0x5394);
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
      uVar5 = FUN_100a3200(uVar4,*(undefined2 *)(param_1 + 0xfc));
      *(int *)(param_1 + 0xf8) = (int)uVar5;
      if ((uVar5 & 0xffffffff) != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
        FUN_100a3200(uVar5,local_3a,local_3c);
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
        FUN_100a3200((double)*(float *)(puVar3 + 4),*(undefined4 *)(param_1 + 0xf2),
                     *(undefined4 *)(param_1 + 0xf8),*(undefined2 *)(param_1 + 0xf6),
                     sStack_3e + (short)(int)((double)(fVar1 * fVar2) / dVar6),
                     *(undefined2 *)(param_1 + 0x132),*(undefined1 *)(param_1 + 0x116),
                     *(undefined1 *)(param_1 + 0x117),*(undefined2 *)(param_1 + 0x10a));
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
        FUN_100a3200(*(undefined4 *)(local_6c + 0x5350),param_1,param_1 + 0x10c);
      }
    }
  }
  return;
}


// ==== .MakeObject__14UnScaledSpriteFP9WorldItem @ 10098b60 ====

longlong .debug::_MakeObject__14UnScaledSpriteFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x134);
  if (lVar1 != 0) {
    ___ct__14UnScaledSpriteFv();
  }
  return lVar1;
}
