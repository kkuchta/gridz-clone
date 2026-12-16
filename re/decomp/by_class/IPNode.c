// ==== .__ct__6IPNodeFv @ 10022ee0 ====

undefined4 * .debug::___ct__6IPNodeFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__7NetNodeFv();
  *param_1 = ppuVar1 + -0x9e8;
  *(undefined2 *)(param_1 + 1) = 0x7c;
  *(undefined4 *)((int)param_1 + 0x282) = 0;
  return param_1;
}


// ==== .__dt__6IPNodeFv @ 10022f50 ====

undefined4 * .debug::___dt__6IPNodeFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100afc30;
    ___dt__7NetNodeFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .BuildSelfNode__6IPNodeFPUcUc @ 10022fe0 ====

void .debug::_BuildSelfNode__6IPNodeFPUcUc(int param_1,undefined8 param_2,undefined8 param_3)

{
  .glue::OTInetGetInterfaceInfo(param_1 + 0x5a,0xffffffffffffffff);
  *(undefined4 *)(param_1 + 0x282) = *(undefined4 *)(param_1 + 0x5a);
  _BuildSelfNode__7NetNodeFPUcUc(param_1,param_2,param_3);
  return;
}


// ==== .SendAddPlayer__6IPNodeFP7NetGameP13NetConnection @ 10023080 ====

undefined8
.debug::_SendAddPlayer__6IPNodeFP7NetGameP13NetConnection
          (int param_1,undefined8 param_2,undefined8 param_3)

{
  undefined1 local_60 [6];
  undefined1 auStack_5a [90];
  
  _CopyPascalString(auStack_5a,param_1 + 0xc);
  _SendData__7NetGameFP13NetConnectionUcPc(param_2,param_3,3,local_60);
  return 0;
}


// ==== .InitFromStream__6IPNodeFPv @ 10023150 ====

void .debug::_InitFromStream__6IPNodeFPv(int param_1,int param_2)

{
  _InitFromStream__7NetNodeFPv();
  *(undefined4 *)(param_1 + 0x282) = *(undefined4 *)(param_2 + 0x48);
  return;
}


// ==== .GetIPNodeAddress__6IPNodeFv @ 100231d0 ====

undefined4 .debug::_GetIPNodeAddress__6IPNodeFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x282);
}
