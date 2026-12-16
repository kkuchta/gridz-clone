// ==== .__ct__24GridBombButtonControllerFv @ 1006b410 ====

int * .debug::___ct__24GridBombButtonControllerFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__18PGButtonControllerFv();
  *param_1 = (int)(ppuVar1 + 0x304);
  return param_1;
}


// ==== .__dt__24GridBombButtonControllerFv @ 1006b490 ====

undefined4 * .debug::___dt__24GridBombButtonControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2fe0;
    ___dt__18PGButtonControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .SetPlayer__24GridBombButtonControllerFP17PlayerPieceSprite @ 1006b530 ====

void .debug::_SetPlayer__24GridBombButtonControllerFP17PlayerPieceSprite
               (int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x8a) = param_2;
  return;
}


// ==== .CheckButtonDoor__24GridBombButtonControllerFl @ 1006b590 ====

void .debug::_CheckButtonDoor__24GridBombButtonControllerFl(int param_1)

{
  short sVar1;
  
  if (*(int *)(param_1 + 0x8a) != 0) {
    sVar1 = _GetNumberOfGridBombs__17PlayerPieceSpriteFv();
    if (sVar1 < 1) {
      _CloseDoor__18PGButtonControllerFv(param_1);
      *(undefined1 *)(param_1 + 0x7e) = 0;
    }
    else {
      _OpenDoor__18PGButtonControllerFv(param_1);
      *(undefined1 *)(param_1 + 0x7e) = 1;
    }
  }
  return;
}


// ==== .MakeObject__24GridBombButtonControllerFP9WorldItem @ 1006b640 ====

longlong .debug::_MakeObject__24GridBombButtonControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x8e);
  if (lVar1 != 0) {
    ___ct__24GridBombButtonControllerFv();
  }
  return lVar1;
}
