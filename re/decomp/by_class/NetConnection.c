// ==== .__ct__13NetConnectionFv @ 1001f820 ====

int * .debug::___ct__13NetConnectionFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9GDCObjectFv();
  *param_1 = (int)(ppuVar1 + -0xa31);
  *(undefined2 *)(param_1 + 1) = 0x70;
  *(undefined1 *)(param_1 + 3) = 0;
  *(undefined1 *)((int)param_1 + 0xd) = 0;
  *(undefined1 *)((int)param_1 + 0xe) = 0;
  *(undefined1 *)((int)param_1 + 0x11) = 0;
  param_1[5] = 0x200;
  return param_1;
}


// ==== .__dt__13NetConnectionFv @ 1001f8b0 ====

undefined4 * .debug::___dt__13NetConnectionFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100afb0c;
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .JoinGame__13NetConnectionFPUcPUcUc @ 1001f940 ====

undefined8 .debug::_JoinGame__13NetConnectionFPUcPUcUc(void)

{
  return 0;
}


// ==== .OpenSocket__13NetConnectionFv @ 1001f980 ====

undefined8 .debug::_OpenSocket__13NetConnectionFv(void)

{
  return 0;
}


// ==== .Init__13NetConnectionFv @ 1001f9c0 ====

undefined8 .debug::_Init__13NetConnectionFv(void)

{
  return 0;
}


// ==== .CloseSocket__13NetConnectionFv @ 1001fa00 ====

undefined8 .debug::_CloseSocket__13NetConnectionFv(void)

{
  return 0;
}


// ==== .AdvertiseService__13NetConnectionFPUcPUcUc @ 1001fa40 ====

undefined8 .debug::_AdvertiseService__13NetConnectionFPUcPUcUc(void)

{
  return 0;
}


// ==== .UnAdvertiseService__13NetConnectionFv @ 1001fa90 ====

undefined8 .debug::_UnAdvertiseService__13NetConnectionFv(void)

{
  return 0;
}


// ==== .StartListening__13NetConnectionFv @ 1001fad0 ====

undefined8 .debug::_StartListening__13NetConnectionFv(void)

{
  return 0;
}


// ==== .StopListening__13NetConnectionFv @ 1001fb10 ====

undefined8 .debug::_StopListening__13NetConnectionFv(void)

{
  return 0;
}


// ==== .Shutdown__13NetConnectionFv @ 1001fb50 ====

void .debug::_Shutdown__13NetConnectionFv(undefined8 param_1)

{
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
  FUN_100a3200();
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
  FUN_100a3200(param_1);
  return;
}


// ==== .AcceptConnection__13NetConnectionFPv @ 1001fbd0 ====

undefined8 .debug::_AcceptConnection__13NetConnectionFPv(void)

{
  return 0;
}


// ==== .MakeNetNode__13NetConnectionFv @ 1001fc10 ====

longlong .debug::_MakeNetNode__13NetConnectionFv(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x5a);
  if (lVar1 != 0) {
    ___ct__7NetNodeFv();
  }
  return lVar1;
}


// ==== .GetNextMessageHeader__13NetConnectionFP16NetMessageHeader @ 1001fc90 ====

undefined8
.debug::_GetNextMessageHeader__13NetConnectionFP16NetMessageHeader(undefined8 param_1,int param_2)

{
  *(undefined1 *)(param_2 + 1) = 0;
  return 0xffffffffffffffff;
}


// ==== .WriteData__13NetConnectionFP16NetMessageHeaderPc @ 1001fcf0 ====

undefined8 .debug::_WriteData__13NetConnectionFP16NetMessageHeaderPc(void)

{
  return 0;
}


// ==== .ReadData__13NetConnectionFPcl @ 1001fd40 ====

undefined8 .debug::_ReadData__13NetConnectionFPcl(void)

{
  return 0;
}


// ==== .SetConnectionOpen__13NetConnectionFUc @ 1001fd80 ====

void .debug::_SetConnectionOpen__13NetConnectionFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0xc) = param_2;
  *(undefined1 *)(param_1 + 0xd) = 0;
  return;
}


// ==== .IsConnectionOpen__13NetConnectionFv @ 1001fdd0 ====

undefined1 .debug::_IsConnectionOpen__13NetConnectionFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0xc);
}


// ==== .CloseConnection__13NetConnectionFUc @ 1001fe10 ====

undefined8 .debug::_CloseConnection__13NetConnectionFUc(int param_1)

{
  *(undefined1 *)(param_1 + 0xd) = 0;
  return 0;
}


// ==== .HasConnectionFailed__13NetConnectionFv @ 1001fe60 ====

undefined1 .debug::_HasConnectionFailed__13NetConnectionFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0xd);
}


// ==== .RequestConnectionTo__13NetConnectionFPUcP7NetNode @ 1001feb0 ====

undefined8 .debug::_RequestConnectionTo__13NetConnectionFPUcP7NetNode(void)

{
  return 0;
}


// ==== .GetBufferLimit__13NetConnectionFv @ 1001ff00 ====

undefined4 .debug::_GetBufferLimit__13NetConnectionFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x14);
}


// ==== .WriteBuffer__13NetConnectionFPUcUl @ 1001ff40 ====

undefined8 .debug::_WriteBuffer__13NetConnectionFPUcUl(void)

{
  return 0;
}


// ==== .DrawDebugInfo__13NetConnectionFP6Window @ 1001ff80 ====

void .debug::_DrawDebugInfo__13NetConnectionFP6Window(void)

{
  return;
}
