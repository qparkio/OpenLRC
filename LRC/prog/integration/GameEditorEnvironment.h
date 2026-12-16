#pragma once

namespace lrc::game {
// External editor-environment lifecycle consumed by the recovered fly scene.
// Declarations only: they do not manufacture an environment implementation.
void InitializeGameEditorEnvironment(); //006f8958
void ReleaseGameEditorEnvironment();
void SetGameEditorCameraAngles(float horizontal, float vertical); //006f48c4
void SetGameEditorCameraPosition(float x, float y, float z); //006f7c1c
}
