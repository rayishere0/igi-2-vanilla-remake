import os, sys, re

j_calls = [
    'PatrolPath_Open', 'PatrolPathCommand_Open', 'AISquad_Open', 'HumanAI_Open', 'HumanAIConfig_Open',
    'AmbientArea_Open', 'GlassContainer_Open', 'GlassShatter_Open', 'Glass_Open', 'RadarDish_Open',
    'Building_Open', 'GenericTBA_Open', 'Door_Open', 'Switch_Open', 'Cabinet_Open', 'Terminal_Open',
    'SCamera_Open', 'SCameraControl_Open', 'AlarmControl_Open', 'Ladder_Open', 'Fence_Open', 'Wire_Open',
    'GenericPhysicsObj_Open', 'GenericPhysicsMagicObj_Open', 'Elevator_Open', 'Lift_Open',
    'ElevatorFloorIndicator_Open', 'ExplodeMagicObj_Open', 'SimpointObjGenerator_Open', 'Generator_Open',
    'Radio_Open', 'MineField_Open', 'AlarmLight_Open', 'RotatingObject_Open', 'PlaceExplosiveTBA_Open',
    'SoundGenerator_Open', 'ConveyorBelt_Open', 'SpawnArea_Open', 'SpawnPoint_Open', 'GunShotEffect_Open',
    'Smoke_Open', 'EnvironmentSound_Open', 'RainEffect_Open', 'MosquitoSwarm_Open', 'BirdFlock_Open',
    'Rudder_Open', 'Hatch_Open', 'Gear_Open', 'CockpitShield_Open', 'Plane_Open', 'Heli_Open',
    'Wheel_Open', 'Car_Open', 'Rotor_Open', 'Afterburner_Open', 'Train_Open', 'Missile_Open',
    'HitZone_Open', 'RocketPod_Open', 'HeliDoor_Open', 'HeliWheel_Open', 'CarDoor_Open', 'CarAI_Open',
    'ConditionalSound_Open', 'MenuManager_Open', 'Cursor_Open', 'MenuWindow_Open', 'ControlsMenu_Open',
    'ModelViewBox_Open', 'MenuFrame_Open', 'MenuScreen_Open', 'MenuButton_Open', 'MenuText_Open',
    'SlideBar_Open', 'ListBox_Open', 'ToggleBox_Open', 'InputBox_Open', 'AsciiBox_Open',
    'ScrollListBox_Open', 'PictureBox_Open', 'TextBox_Open', 'TypeWriterBox_Open', 'DialogWindow_Open',
    'BackgroundFX_Open', 'MenuLoader_Open', 'ColumnView_Open', 'ColumnViewColumn_Open', 'MenuStatsScreen_Open'
]

# Read android_pointer_globals.c
with open('igi2-decomp/runtime/android_pointer_globals.c', 'r') as f:
    globals_content = f.read()

globals_state = {}
for line in globals_content.splitlines():
    line_s = line.strip()
    if not line_s or line_s.startswith('//') or line_s.startswith('#'):
        continue
    m = re.search(r'([A-Za-z0-9_]+)\s*(=|;)', line_s)
    if m:
        name = m.group(1)
        has_init = (m.group(2) == '=')
        globals_state[name] = has_init

# Load all c files once
files_data = {}
for root, dirs, files in os.walk('igi2-decomp/src'):
    for fn in files:
        if fn.endswith('.c'):
            p = os.path.join(root, fn)
            with open(p, 'r', encoding='latin1') as f:
                files_data[p] = f.read()

print(f"Loaded {len(files_data)} C source files.", flush=True)

for call in j_calls:
    found = False
    for p, code in files_data.items():
        m = re.search(r'\b' + call + r'\s*\([^)]*\)\s*\{', code)
        if m:
            found = True
            start = m.start()
            end = code.find('\n}\n', start)
            if end == -1: end = start + 3000
            fn_code = code[start:end+3]
            
            used_uninit = []
            for gname, is_init in globals_state.items():
                if not is_init and re.search(r'\b' + gname + r'\b', fn_code):
                    used_uninit.append(gname)
            
            has_ptr_loop = bool(re.search(r'while\s*\(\s*\([a-z_0-9\s*]+\)\s*[a-zA-Z0-9_]+\s*<\s*\d{6,}', fn_code))
            
            sub_calls = re.findall(r'([A-Za-z0-9_]+)\s*\(', fn_code)
            for sc in sub_calls:
                if sc.endswith('_RegisterCommands') or sc.endswith('_Init') or sc.endswith('_RegisterSymbols'):
                    m2 = re.search(r'\b' + sc + r'\s*\([^)]*\)\s*\{', code)
                    if m2:
                        s2 = m2.start()
                        e2 = code.find('\n}\n', s2)
                        if e2 == -1: e2 = s2 + 3000
                        sc_code = code[s2:e2+3]
                        for gname, is_init in globals_state.items():
                            if not is_init and re.search(r'\b' + gname + r'\b', sc_code):
                                if gname not in used_uninit:
                                    used_uninit.append(gname)

            if used_uninit or has_ptr_loop:
                print(f'{call} in {os.path.basename(p)}:', flush=True)
                if used_uninit:
                    print(f'   Uninitialized globals: {used_uninit}', flush=True)
                if has_ptr_loop:
                    print(f'   WARNING: Has pointer comparison loop!', flush=True)
            break
    if not found:
        print(f'{call}: NOT FOUND in src/', flush=True)

print("Audit complete.", flush=True)
