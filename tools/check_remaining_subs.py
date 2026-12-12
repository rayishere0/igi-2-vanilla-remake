import os, re

subs = [
    'Rotor_Open', 'Afterburner_Open', 'Train_Open', 'Missile_Open', 'HitZone_Open',
    'RocketPod_Open', 'HeliDoor_Open', 'HeliWheel_Open', 'CarDoor_Open', 'CarAI_Open',
    'ConditionalSound_Open', 'MenuManager_Open', 'Cursor_Open', 'MenuWindow_Open',
    'ControlsMenu_Open', 'ModelViewBox_Open', 'MenuFrame_Open', 'MenuScreen_Open',
    'MenuButton_Open', 'MenuText_Open', 'SlideBar_Open', 'ListBox_Open', 'ToggleBox_Open',
    'InputBox_Open', 'AsciiBox_Open', 'ScrollListBox_Open', 'PictureBox_Open', 'TextBox_Open',
    'TypeWriterBox_Open', 'DialogWindow_Open', 'BackgroundFX_Open', 'MenuLoader_Open',
    'ColumnView_Open', 'ColumnViewColumn_Open', 'MenuStatsScreen_Open'
]

src_dir = 'igi2-decomp/src'
for root, dirs, files in os.walk(src_dir):
    for fn in files:
        if fn.endswith('.c'):
            p = os.path.join(root, fn)
            with open(p, 'r', encoding='latin1') as f:
                code = f.read()
            for s in subs:
                m = re.search(r'\b' + s + r'\s*\([^)]*\)\s*\{', code)
                if m:
                    start = m.start()
                    end = code.find('\n}\n', start)
                    if end == -1: end = start + 3000
                    fn_body = code[start:end+3]
                    # check for ParameterList_Derive or ParameterList_AddParameter or casts
                    for line in fn_body.splitlines():
                        if 'ParameterList_Derive' in line:
                            print(f'{s} in {fn}: {line.strip()}')
                        if re.search(r'while\s*\(\s*\([a-z_0-9\s*]+\)\s*[a-zA-Z0-9_]+\s*<\s*\d{6,}', line):
                            print(f'{s} in {fn}: POINTER LOOP: {line.strip()}')
                        if 'SpyBrowser' in line:
                            print(f'{s} in {fn}: SPYBROWSER: {line.strip()}')
