// ==== .__ct__10TileSpriteFv @ 1006bf50 ====

undefined4 * .debug::___ct__10TileSpriteFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10BackgroundFv();
  *param_1 = ppuVar1 + 0x34e;
  *(undefined2 *)(param_1 + 1) = 0xb5;
  return param_1;
}


// ==== .__dt__10TileSpriteFv @ 1006bfc0 ====

undefined4 * .debug::___dt__10TileSpriteFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3108;
    ___dt__10BackgroundFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .AddToScene__10TileSpriteFP6Camera @ 1006c050 ====

void .debug::_AddToScene__10TileSpriteFP6Camera(int param_1,undefined8 param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int local_4c;
  undefined1 local_18 [2];
  short local_16;
  short local_12;
  
  uVar2 = 0;
  if (*(int *)(param_1 + 0xf8) != 0) {
    if (*(int *)(param_1 + 0xf2) == 0) {
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
      uVar1 = FUN_100a3200(param_2);
      if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
        uVar2 = FUN_100a3200(uVar1,*(undefined2 *)(param_1 + 0xfc));
      }
      if ((uVar2 & 0xffffffff) != 0) {
        _CopyTo__9OffScreenFP9OffScreensP15OpaqueRgnHandle
                  (uVar2,*(undefined4 *)(param_1 + 0xf8),0,0);
      }
    }
    else {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200(*(int *)(param_1 + 0xf2),*(undefined2 *)(param_1 + 0x114),local_18);
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
      FUN_100a3200((double)**(float **)(local_4c + -0x7118),*(undefined4 *)(param_1 + 0xf2),
                   *(undefined4 *)(param_1 + 0xf8),*(undefined2 *)(param_1 + 0xf6),
                   ((longlong)local_12 - (longlong)local_16 & 0xffffffffU) >> 0x1f,
                   *(undefined2 *)(param_1 + 0x114),*(undefined1 *)(param_1 + 0x116),
                   *(undefined1 *)(param_1 + 0x117),*(undefined2 *)(param_1 + 0x10a));
    }
  }
  return;
}


// ==== .SetField__10TileSpriteFs @ 1006c1c0 ====

void .debug::_SetField__10TileSpriteFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0xfc) = param_2;
  return;
}


// ==== .MakeObject__10TileSpriteFP9WorldItem @ 1006c200 ====

longlong .debug::_MakeObject__10TileSpriteFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x118);
  if (lVar1 != 0) {
    ___ct__10TileSpriteFv();
  }
  return lVar1;
}
