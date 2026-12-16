// ==== .__ct__16SharedCollectionFv @ 100476f0 ====

undefined4 * .debug::___ct__16SharedCollectionFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__14Collection_gdcFv();
  *param_1 = ppuVar1 + -0x268;
  *(undefined2 *)(param_1 + 7) = 1;
  return param_1;
}


// ==== .__dt__16SharedCollectionFv @ 10047770 ====

undefined4 * .debug::___dt__16SharedCollectionFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = s_No_Room_In_Buffer_For_Data_100b1a16 + 0x1a;
    ___dt__14Collection_gdcFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .GetReference__16SharedCollectionFv @ 10047810 ====

void .debug::_GetReference__16SharedCollectionFv(int param_1)

{
  *(short *)(param_1 + 0x1c) = *(short *)(param_1 + 0x1c) + 1;
  return;
}


// ==== .RemoveReference__16SharedCollectionFv @ 10047860 ====

bool .debug::_RemoveReference__16SharedCollectionFv(int param_1)

{
  short sVar1;
  
  sVar1 = *(short *)(param_1 + 0x1c) + -1;
  *(short *)(param_1 + 0x1c) = sVar1;
  return 0 < sVar1;
}
