# Architecture and scope

Runtime module: WayfarerReborn. Native AValeCharacter owns character movement, input consumption and the camera spring arm. UValeMovementConfig supplies all locomotion and camera defaults. BP_ValeCharacter owns art, animation, input actions and the tuning asset; no mesh paths are embedded in native locomotion code. BP_ValeGameMode selects the player character. Enhanced Input owns keyboard/mouse and controller mappings.

Content namespace: /Game/Wayfarer/{Core,Character,Input,Environment,Maps,VFX}. Vendor assets stay in their original package paths to preserve references and provenance. The Epic template test map and mannequin are temporary validation resources, not final Ashen Vale artwork.

Editor tooling is under Tools, outside cooked Content. PythonScriptPlugin and EditorScriptingUtilities are editor-only. Tools/setup_character.py creates or updates the native character's presentation Blueprint and assets. Tools/Build.ps1 compiles the editor; -Package also builds/cooks/stages/archives Windows. Test output belongs in Evidence or Saved; never infer a successful build from an attempted command.

Future systems: use actor components/interfaces for combat state, data assets for attack definitions, animation montages/notifies for authored contact windows, Niagara systems for pooled effects and Level Sequences for cinematics. These are extension conventions only; this milestone does not implement combat or cinematics.

Initial laptop profile: DX12/SM6, Lumen, virtual shadows, 1080p, High scalability, TSR-compatible resolution scale, 60 FPS cap. Hardware ray tracing is not required. These are provisional settings pending native measurements on the RTX 4070 laptop. Record frame time, memory, temperature/power conditions and actual output resolution before declaring a performance target met.
