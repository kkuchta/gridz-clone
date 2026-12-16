// ==== .__ct__26EnergySuckButtonControllerFv @ 1006b1a0 ====

int * .debug::___ct__26EnergySuckButtonControllerFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__24GridBombButtonControllerFv();
  *param_1 = (int)(ppuVar1 + 0x2f2);
  return param_1;
}


// ==== .__dt__26EnergySuckButtonControllerFv @ 1006b220 ====

undefined4 * .debug::___dt__26EnergySuckButtonControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2f98;
    ___dt__24GridBombButtonControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .CheckButtonDoor__26EnergySuckButtonControllerFl @ 1006b2c0 ====

void .debug::_CheckButtonDoor__26EnergySuckButtonControllerFl(int param_1)

{
  short sVar1;
  
  if (*(int *)(param_1 + 0x8a) != 0) {
    sVar1 = _GetNumberOfEnergySucks__17PlayerPieceSpriteFv();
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


// ==== .MakeObject__26EnergySuckButtonControllerFP9WorldItem @ 1006b380 ====

longlong .debug::_MakeObject__26EnergySuckButtonControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x8e);
  if (lVar1 != 0) {
    ___ct__26EnergySuckButtonControllerFv();
  }
  return lVar1;
}
