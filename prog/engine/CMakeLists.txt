# The legacy codecs use the same allocator as the engine and game.
add_library(lrc_engine_codec_boundary STATIC recovery/MonolithCodecMemory.cpp)
target_include_directories(lrc_engine_codec_boundary PRIVATE
    . include ../../LRC/prog)

set(LUA502_DIR "${CMAKE_CURRENT_SOURCE_DIR}/ScriptSys/vendor/lua-5.0.2")
set(LUA502_CORE
    lapi lcode ldebug ldo ldump lfunc lgc llex lmem lobject lopcodes lparser
    lstate lstring ltable ltm lundump lvm lzio
)
set(LUA502_SOURCES)
foreach(unit IN LISTS LUA502_CORE)
    list(APPEND LUA502_SOURCES "${LUA502_DIR}/src/${unit}.c")
endforeach()
foreach(unit lauxlib lbaselib ltablib liolib lstrlib lmathlib ldblib)
    list(APPEND LUA502_SOURCES "${LUA502_DIR}/src/lib/${unit}.c")
endforeach()
# Sole provider of the vendor Lua 5.0.2 standard C API and existing VM transport.
add_library(lrc_lua502 STATIC ${LUA502_SOURCES})
target_sources(lrc_lua502 PRIVATE ScriptSys/LuaExceptionTransport.cpp)
target_include_directories(lrc_lua502 PUBLIC "${LUA502_DIR}/include" PRIVATE "${LUA502_DIR}/src")
target_compile_definitions(lrc_lua502 PRIVATE _CRT_SECURE_NO_WARNINGS)
if(MSVC)
    # Lua's C API can throw the recovered LuaException. /EHsc would let C++
    # callers omit destructors around extern-C API calls; preserve that unwind.
    target_compile_options(lrc_lua502 PUBLIC
        "$<$<COMPILE_LANGUAGE:CXX>:/EHs>" "$<$<COMPILE_LANGUAGE:CXX>:/EHc->")
endif()

# The original executable identifies zlib 1.2.3. Keep that codec version and
# prefix its symbols so it can coexist with another host's zlib installation.
set(ZLIB123_DIR "${CMAKE_CURRENT_SOURCE_DIR}/recovery/vendor/zlib-1.2.3")
add_library(lrc_zlib123 STATIC
    "${ZLIB123_DIR}/adler32.c" "${ZLIB123_DIR}/crc32.c"
    "${ZLIB123_DIR}/inffast.c" "${ZLIB123_DIR}/inflate.c"
    "${ZLIB123_DIR}/inftrees.c" "${ZLIB123_DIR}/zutil.c")
target_include_directories(lrc_zlib123 PRIVATE "${ZLIB123_DIR}")
target_compile_definitions(lrc_zlib123 PRIVATE Z_PREFIX _CRT_SECURE_NO_WARNINGS)

# Only typed, readable recovery units. Raw Ghidra evidence and the former
# high-level facade are not included as if they were restored engine sources.
# IJG release 6 (2 August 1995), with the Dagor memory and file adapters in
# JpegImage.cpp. The original codec sources and their license remain intact.
set(JPEG6_DIR "${CMAKE_CURRENT_SOURCE_DIR}/recovery/vendor/jpeg-6")
set(JPEG6_UNITS
    jcapimin jcapistd jccoefct jccolor jcdctmgr jchuff jcinit jcmainct
    jcmarker jcmaster jcomapi jcparam jcphuff jcprepct jcsample jctrans
    jdapimin jdapistd jdcoefct jdcolor jddctmgr jdhuff jdinput jdmainct
    jdmarker jdmaster jdmerge jdphuff jdpostct jdsample jdtrans jerror
    jfdctflt jfdctfst jfdctint jidctflt jidctfst jidctint jidctred jmemmgr
    jquant1 jquant2 jutils)
set(JPEG6_SOURCES)
foreach(unit IN LISTS JPEG6_UNITS)
    list(APPEND JPEG6_SOURCES "${JPEG6_DIR}/${unit}.c")
endforeach()
add_library(lrc_jpeg6 STATIC ${JPEG6_SOURCES})
target_include_directories(lrc_jpeg6 PUBLIC "${JPEG6_DIR}")
target_compile_definitions(lrc_jpeg6 PRIVATE _CRT_SECURE_NO_WARNINGS)

add_library(lrc_engine_recovered STATIC
    # Global compatibility providers required by prog AI, car and resources.
    dagor_io.cpp
    dagor_math.cpp
    recovery/foundation_memory.cpp
    recovery/foundation_streams.cpp
    recovery/foundation_namemap.cpp
    recovery/foundation_math.cpp
    recovery/foundation_datablock.cpp
    recovery/foundation_datablock_text.cpp
    recovery/foundation_legacy_numeric.cpp
    recovery/foundation_simple_pblock.cpp
    recovery/foundation_dobject.cpp
    recovery/foundation_sort.cpp
    recovery/foundation_ini.cpp
    recovery/foundation_ini_writer.cpp
    recovery/foundation_containers.cpp
    recovery/foundation_string_format.cpp
    recovery/foundation_legacy_decimal.cpp
    recovery/foundation_string_replace.cpp
    recovery/foundation_zlib.cpp
    recovery/foundation_owned_streams.cpp
    recovery/foundation_file_streams.cpp
    recovery/foundation_vfs.cpp
    recovery/foundation_vfs_exists.cpp
    recovery/foundation_vfs_resolve.cpp
    recovery/foundation_filenames.cpp
    recovery/foundation_ale_archive.cpp
    recovery/foundation_ale_search.cpp
    recovery/foundation_ale_filesystem.cpp
    recovery/foundation_synchronization.cpp
    recovery/foundation_lifecycle.cpp
    recovery/foundation_core_startup.cpp
    recovery/foundation_global_names.cpp
    recovery/foundation_diagnostics.cpp
    recovery/foundation_vfs_bootstrap.cpp
    recovery/foundation_vfs_startup.cpp
    recovery/async_file_requests.cpp
    recovery/async_buffered_input.cpp
    recovery/async_input_stream.cpp
    memory/MoreCore.cpp
    memory/Dlmalloc.c
    memory/MemoryManagers.cpp
    memory/MathCpuDispatch.cpp
    memory/MathSquareRoot.cpp
    memory/MathScalarBits.cpp
    memory/MathExtended.cpp
    recovery/async_file_handles.cpp
    recovery/resource_loading.cpp
    recovery/foundation_physical_filesystem.cpp
    recovery/foundation_physical_file_ops.cpp
    recovery/foundation_string_concat.cpp
    recovery/streaming.cpp
    recovery/streaming_config.cpp
    recovery/streaming_resources.cpp
    recovery/physical_materials.cpp
    recovery/resource_paths.cpp
    recovery/game_resources.cpp
    recovery/game_resource_packs.cpp
    recovery/game_resource_directory.cpp
    recovery/game_resource_factories.cpp
    recovery/managed_textures.cpp
    recovery/dtx_loader.cpp
    recovery/dtx_files.cpp
    recovery/dtx_async.cpp
    recovery/dtx_resource_codec.cpp
    core/CollisionFxInterface.cpp
    core/PhysicalSounds.cpp
    core/UserInputBuffer.cpp
    core/UserInputDrivers.cpp
    core/UserInputRegistration.cpp
    core/UserInputLua.cpp
    core/GuiInputDevices.cpp
    core/GuiInputEvents.cpp
    core/GuiInputModules.cpp
    core/RecoveredInputClassModules.cpp
    core/RecoveredWindowModules.cpp
    core/RecoveredApplicationWindow.cpp
    core/CpuStartup.cpp
    core/InputModuleRegistration.cpp
    core/ApplicationStartup.cpp
    core/ConsoleRegistry.cpp
    core/CommandDispatcher.cpp
    core/CommandFiles.cpp
    core/ConsoleDisplay.cpp
    core/ConsoleLifecycle.cpp
    core/ConsoleBuffer.cpp
    core/ConsoleHelp.cpp
    core/ConsoleValues.cpp
    core/ConsoleHistory.cpp
    core/ConsoleControls.cpp
    gui/ConsoleRenderer.cpp
    gui/ConsoleEvents.cpp
    gui/ConsoleStartup.cpp
    core/ConsoleOutputAdapter.cpp
    core/ApplicationConsole.cpp
    core/ApplicationCommandNames.cpp
    core/ApplicationCommands.cpp
    gui/ScreenLog.cpp
    gui/ScreenLogRenderer.cpp
    gui/ScreenLogLifecycle.cpp
    gui/WidgetVisibility.cpp
    gui/WidgetInputBridge.cpp
    gui/WidgetFocus.cpp
    gui/WidgetHierarchy.cpp
    gui/WidgetEventRouting.cpp
    gui/WidgetCapture.cpp
    gui/WidgetGeometry.cpp
    gui/WidgetGeometryCompute.cpp
    gui/WidgetEventFallback.cpp
    gui/WidgetConstruction.cpp
    gui/WidgetDestruction.cpp
    gui/WidgetExpressionLifecycle.cpp
    gui/WidgetTreeLookup.cpp
    gui/WidgetMetricsUpdate.cpp
    gui/WidgetProperties.cpp
    gui/WidgetLayoutNode.cpp
    gui/WidgetLayoutLuaBridge.cpp
    gui/WidgetVisualState.cpp
    gui/WidgetVisualPropertyObjects.cpp
    gui/WidgetPropertyCache.cpp
    core/CameraPoseMath.cpp
    core/CameraPoseController.cpp
    core/CameraPoseLifecycle.cpp
    gui/WidgetLuaDistanceEvaluation.cpp
    gui/WidgetLuaHookConfiguration.cpp
    gui/ConsoleVisibilityComposition.cpp
    gui/GuiTextFonts.cpp
    gui/GuiDrawState.cpp
    gui/GuiRendererParameters.cpp
    gui/GuiClippingTransforms.cpp
    gui/GuiQuadPrimitives.cpp
    gui/GuiTextDrawing.cpp
    gui/GuiGlyphDrawing.cpp
    gui/GuiBatchSubmission.cpp
    gui/GuiCachePools.cpp
    gui/GuiCacheMaterialSelection.cpp
    ScriptSys/SystemLuaBindings.cpp
    ScriptSys/NativeModule.cpp
    ScriptSys/NativeModuleLoader.cpp
    ScriptSys/NativeModuleInterface.cpp
    ScriptSys/GameLuaRuntime.cpp
    ScriptSys/GameLuaEngineAdapter.cpp
    ScriptSys/ScriptSystem.cpp
    gui/GuiLuaConstants.cpp
    gui/GuiDistanceLua.cpp
    gui/GuiStartupBindings.cpp
    gui/StdGuiBoxVisualLua.cpp
    gui/StdGuiGraphVisualLua.cpp
    gui/GuiSliderRendererLua.cpp
    gui/GuiEventLua.cpp
    gui/GuiEventHandlerLua.cpp
    gui/GuiButtonPropertyFields.cpp
    gui/GuiButtonControl.cpp
    gui/GuiButtonLua.cpp
    gui/GuiButtonProperties.cpp
    gui/GuiButtonRendererLua.cpp
    gui/GuiCaptureContainer.cpp
    gui/GuiFocusContainer.cpp
    gui/GuiContainerInputRouting.cpp
    gui/GuiVisualListRendererLua.cpp
    gui/GuiVisualListProperties.cpp
    gui/GuiVisualListPropertyFields.cpp
    gui/GuiVisualListCore.cpp
    gui/GuiVisualListControl.cpp
    gui/GuiVisualListLayout.cpp
    gui/GuiVisualListScroll.cpp
    gui/GuiVisualListInstantSelection.cpp
    gui/GuiTextEditControl.cpp
    gui/GuiTextEditProperties.cpp
    gui/GuiTextEdit.cpp
    recovery/lrc_level_pack.cpp
    gui/GuiTextEditLua.cpp
    gui/GuiTextEditLuaProperties.cpp
    gui/StdGuiTextEditRenderer.cpp
    gui/GuiVisualListEventLua.cpp
    gui/GuiVisualListLua.cpp
    gui/GuiRootInputLua.cpp
    gui/GuiPictureResource.cpp
    gui/StdGuiPictureVisual.cpp
    gui/StdGuiPictureVisualLua.cpp
    gui/GuiWindowContainer.cpp
    gui/GuiButtonLifecycle.cpp
    gui/GuiButtonSound.cpp
    gui/GuiSolidBoxHittester.cpp
    gui/GuiRendererFactory.cpp
    gui/GuiHLSwitchVisualLua.cpp
    gui/GuiMorphingVisualLua.cpp
    gui/GuiBitmapFontLua.cpp
    gui/GuiTextureTextVisualLua.cpp
    gui/GuiTextMeasurement.cpp
    gui/StdGuiSimpleTextVisualLua.cpp
    ScriptSys/ScriptInputBuffer.cpp
    memory/MathExponentAndRemainder.cpp
    memory/MathExponentialLogarithm.cpp
    memory/MathExponentialLogarithmDouble.cpp
    memory/MathArctangent.cpp
    memory/MathFloatSineCosine.cpp
    memory/MathDoubleSineCosine.cpp
    memory/MathTangent.cpp
    memory/NameMapLifetime.cpp
    ScriptSys/GameLuaStringCleanup.cpp
    ScriptSys/GameLuaStringStartup.cpp
    ScriptSys/GameLuaMessageFormatting.cpp
    ScriptSys/DebugLuaBindings.cpp
    Shaders/MaterialDescription.cpp
    Shaders/MaterialObject.cpp
    Shaders/MaterialElement.cpp
    Shaders/ShaderMeshVertexData.cpp
    Shaders/ShaderMeshDeclarations.cpp
    Shaders/DynamicShaderBuffer.cpp
    Shaders/RenderElementCache.cpp
    Shaders/ShaderMeshGpuData.cpp
    Shaders/ShaderMeshData.cpp
    Shaders/MaterialMeshChannels.cpp
    core/GuiShortcuts.cpp
    core/GuiShortcutCreation.cpp
    Shaders/ShaderMeshInputTopology.cpp
    Shaders/ShaderMeshFaceOrder.cpp
    Shaders/ShaderMeshFacePermutation.cpp
    Shaders/ShaderMeshFaceSort.cpp
    Shaders/ShaderMeshTangentBasis.cpp
    Shaders/ShaderMeshExtraChannel.cpp
    Shaders/ShaderMeshExtraChannelCreate.cpp
    Shaders/ShaderMeshFaceNormals.cpp
    Shaders/ShaderMeshNestedFaceLinks.cpp
    Shaders/ShaderMeshNormalGroups.cpp
    Shaders/ShaderMeshTangentChannels.cpp
    Shaders/ShaderMeshPackingValues.cpp
    Shaders/ShaderMeshPacking.cpp
    Shaders/ShaderMeshChannelCollector.cpp
    Shaders/ShaderMeshGeometryBuilder.cpp
    Shaders/MaterialElementAcquire.cpp
    Shaders/MaterialElementHostOwner.cpp
    Shaders/ShaderMeshVertexHostOwner.cpp
    drv/input/RecoveredKeyboardDevice.cpp
    drv/input/RecoveredDirectInputKeyboard.cpp
    drv/input/RecoveredDirectInputKeyboardClass.cpp
    drv/input/RecoveredDirectInputKeyboardFactory.cpp
    drv/input/RecoveredDirectInputMouseClass.cpp
    drv/input/RecoveredDirectInputRuntime.cpp
    core/RecoveredEvents.cpp
    core/RecoveredEventLua.cpp
    core/RecoveredEventRegistration.cpp
    core/RecoveredEventHandlers.cpp
    core/RecoveredEventHubLua.cpp
    core/RecoveredDerivedEvents.cpp
    core/RecoveredEventHandlerLuaCall.cpp
    core/RecoveredAccelerators.cpp
    core/RecoveredAcceleratorRegistry.cpp
    core/RecoveredAcceleratorDisplay.cpp
    core/RecoveredLocalization.cpp
    core/RecoveredLocalizationFiles.cpp
    core/RecoveredLanguageConfiguration.cpp
    core/RecoveredBinaryFont.cpp
    core/RecoveredFontTextures.cpp
    core/GuiFonts.cpp
    core/GuiFontDrawing.cpp
    core/GuiFontMeasurement.cpp
    core/GuiFontGlyphs.cpp
    core/GuiFontStartup.cpp
    core/RecoveredLegacyParser.cpp
    core/RecoveredThreadContexts.cpp
    core/RecoveredThreadExceptions.cpp
    core/PhysicalSoundConfiguration.cpp
    core/FmodPhysicalAudio.cpp
    drv/drvdx9/RecoveredDx9.cpp
    drv/drvdx9/RecoveredDx9State.cpp
    drv/drvdx9/RecoveredDx9Blocks.cpp
    drv/drvdx9/RecoveredDx9Texture.cpp
    drv/drvdx9/RecoveredDx9TextureObjects.cpp
    drv/drvdx9/RecoveredDx9TexturePixels.cpp
    drv/drvdx9/RecoveredDx9TextureAccess.cpp
    drv/drvdx9/RecoveredDx9TextureChannels.cpp
    drv/drvdx9/RecoveredDx9TextureDimensions.cpp
    drv/drvdx9/RecoveredDx9TextureCube.cpp
    drv/drvdx9/RecoveredDx9TextureCubePixels.cpp
    drv/drvdx9/RecoveredDx9TextureVolume.cpp
    drv/drvdx9/RecoveredVertexTokens.cpp
    drv/drvdx9/RecoveredPixelTokens.cpp
    drv/drvdx9/RecoveredDx9Pixel.cpp
    drv/drvdx9/RecoveredDx9Targets.cpp
    drv/drvdx9/RecoveredDx9Readback.cpp
    drv/drvdx9/RecoveredDx9Transforms.cpp
    drv/drvdx9/RecoveredDx9DeviceLifecycle.cpp
    drv/drvdx9/RecoveredDx9Adapter.cpp
    drv/drvdx9/RecoveredDx9TextureFormats.cpp
    drv/drvdx9/RecoveredDx9DeviceCreation.cpp
    drv/drvdx9/RecoveredDx9Window.cpp
    drv/drvdx9/RecoveredDx9Initialization.cpp
    drv/drvdx9/RecoveredDx9DriverLifetime.cpp
    drv/drvdx9/RecoveredDx9DriverCommands.cpp
    drv/drvdx9/RecoveredDx9DriverDispatch.cpp
    drv/drvdx9/RecoveredVideoModule.cpp
    drv/drvdx9/VideoFrameServices.cpp
    drv/drvdx9/RendererBootstrap.cpp
    drv/drvdx9/TgaImage.cpp
    drv/drvdx9/JpegImage.cpp
    drv/drvdx9/RendererImageCodecs.cpp
    drv/drvdx9/RecoveredDx9TextureDispatch.cpp
    drv/drvdx9/RecoveredDx9BufferDispatch.cpp
    Shaders/RecoveredShaderGlobals.cpp
    Shaders/RecoveredShaderNames.cpp
    Shaders/RecoveredShaderGlobalLoad.cpp
    Shaders/ShaderVariants.cpp
    Shaders/ShaderVariantProgram.cpp
    Shaders/ShaderVariantState.cpp
    Shaders/ShaderVariantValues.cpp
    drv/drvdx9/RecoveredDx9DriverDiagnostics.cpp
    drv/drvdx9/RecoveredShaderDiagnostics.cpp
    drv/drvdx9/RecoveredDx9Vertex.cpp
    drv/dxt/RecoveredDxtEncoder.cpp
    Shaders/ShaderState.cpp
    Shaders/RecoveredShaderDriver.cpp
    Shaders/RecoveredShaderFunctions.cpp
    Shaders/ShaderScript.cpp
    Shaders/RecoveredShaderMatrices.cpp
    Shaders/RecoveredHdrTexture.cpp
    Shaders/RecoveredHdrDecoder.cpp
    Shaders/RecoveredHdrCodecs.cpp
    ScriptSys/ScriptRuntime.cpp
    ScriptSys/ScriptBindings.cpp
    ScriptSys/PropertyAccess.cpp
    ScriptSys/LuaUserdata.cpp
    ScriptSys/LuaProperties.cpp
    ScriptSys/LuaMathValues.cpp
    ScriptSys/LuaTypeDescription.cpp
    ScriptSys/LuaColorObjectPredicate.cpp
    dagor_script.cpp
    anim_v20/AnimData.cpp
    anim_v20/AnimLeaf.cpp
    anim_v20/AnimState.cpp
    anim_v20/AnimStateLifecycle.cpp
    anim_v20/AnimStateNativeStorage.cpp
    anim_v20/AnimSequenceOwnership.cpp
    anim_v20/AnimGraphOwnership.cpp
    anim_v20/AnimQueue.cpp
    anim_v20/AnimControllers.cpp
    anim_v20/AnimRandom.cpp
    anim_v20/AnimDirectSync.cpp
    anim_v20/AnimTransition.cpp
    anim_v20/AnimLinear.cpp
    anim_v20/AnimGraphControllers.cpp
    anim_v20/AnimPostBlend.cpp
    anim_v20/AnimPostBlendMemory.cpp
    anim_v20/AnimOriginVelocity.cpp
    anim_v20/AnimPose.cpp
    anim_v20/AnimPoseBlend.cpp
    anim_v20/AnimCharacterPose.cpp
    anim_v20/AnimCharacterControl.cpp
    anim_v20/AnimGraphLeaves.cpp
    anim_v20/AnimGraphLoader.cpp
    anim_v20/AnimNodeTree.cpp
    anim_v20/AnimResource.cpp
    anim_v20/AnimResourceCache.cpp
    CutScenes/RecoveredCutscene.cpp
    CutScenes/RecoveredTracks.cpp
    CutScenes/CutsceneObjectLifetime.cpp
    CutScenes/CutsceneEditorAccess.cpp
    CutScenes/CutsceneEditorDrawing.cpp
    CutScenes/RecoveredDocument.cpp
    CutScenes/CutsceneLua.cpp
    CutScenes/CutsceneProperties.cpp
)
target_include_directories(lrc_engine_recovered PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/recovery"
)
target_link_libraries(lrc_engine_recovered PUBLIC
    lrc_lua502 lrc_zlib123 lrc_jpeg6 lrc_engine_codec_boundary
    ws2_32 winmm user32 dinput8 comctl32 d3d9 gdi32 kernel32)
target_compile_options(lrc_engine_recovered PRIVATE /W4)
set_source_files_properties(core/RecoveredThreadContexts.cpp PROPERTIES COMPILE_OPTIONS /EHa)
