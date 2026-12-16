// ==== .__ct__5SceneFv @ 10006dd0 ====

undefined4 * .debug::___ct__5SceneFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9GDCObjectFv();
  *param_1 = ppuVar1 + -0xdd6;
  *(undefined2 *)(param_1 + 1) = 0x83;
  param_1[3] = 0;
  return param_1;
}


// ==== .__dt__5SceneFv @ 10006e40 ====

undefined4 * .debug::___dt__5SceneFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100aec78;
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .IScene__5SceneFv @ 10006ed0 ====

void .debug::_IScene__5SceneFv(void)

{
  return;
}


// ==== .Render__5SceneFP6Camera @ 10006f00 ====

void .debug::_Render__5SceneFP6Camera(void)

{
  return;
}


// ==== .PickClump__5SceneF5PointPv @ 10006f30 ====

undefined8 .debug::_PickClump__5SceneF5PointPv(void)

{
  return 0;
}


// ==== .GetScene__5SceneFv @ 10006f70 ====

undefined4 .debug::_GetScene__5SceneFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0xc);
}


// ==== .RenderBackground__5SceneFv @ 10006fa0 ====

void .debug::_RenderBackground__5SceneFv(void)

{
  return;
}


// ==== .BeginRenderFrame__5SceneFv @ 10006fe0 ====

void .debug::_BeginRenderFrame__5SceneFv(void)

{
  return;
}


// ==== .EndRenderFrame__5SceneFv @ 10007020 ====

void .debug::_EndRenderFrame__5SceneFv(void)

{
  return;
}
