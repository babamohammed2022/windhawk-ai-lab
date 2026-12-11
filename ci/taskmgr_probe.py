"""Task Manager launch probes for the disposable Windows lab runner.
Independent evidence: executable paths and visible windows, not just Wh_Log.
"""
import json
import os
import subprocess
import time


def probe(step, results_dir, windows, screenshot):
    method = step.get('method', 'powershell')
    name = 'taskmgr-' + method
    # This runs only in the disposable CI VM. Close earlier Task Manager instances
    # to avoid counting an unrelated or single-instance handoff as a fresh launch.
    cleanup = "Get-Process taskmgr -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue"
    subprocess.run(['powershell', '-NoProfile', '-Command', cleanup], capture_output=True, timeout=30)
    if method == 'launchtm':
        code = "Start-Sleep -Seconds 4; Start-Process -FilePath ($env:WINDIR + '\\System32\\LaunchTM.exe')"
    elif method == 'powershell':
        code = "Start-Sleep -Seconds 4; Start-Process -FilePath ($env:WINDIR + '\\System32\\Taskmgr.exe')"
    elif method == 'cmd':
        code = "Start-Sleep -Seconds 4; & $env:ComSpec /d /c 'ping -n 5 127.0.0.1 >nul & taskmgr.exe'"
    else:
        raise ValueError('Unsupported Task Manager probe: ' + method)
    launch = subprocess.Popen(['powershell', '-NoProfile', '-Command', code], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    query = "@(Get-CimInstance Win32_Process -Filter \"Name='taskmgr.exe'\" | Select-Object ProcessId,ParentProcessId,ExecutablePath) | ConvertTo-Json -Compress"
    found = []
    deadline = time.monotonic() + 45
    while time.monotonic() < deadline:
        r = subprocess.run(['powershell', '-NoProfile', '-Command', query], capture_output=True, text=True, timeout=15)
        try:
            found = json.loads(r.stdout.strip() or '[]')
            if isinstance(found, dict): found = [found]
        except ValueError:
            found = []
        if found: break
        time.sleep(1)
    time.sleep(4)
    visible = windows()
    own = [p for p in found
           if '\\mod-storage\\' in os.path.normpath(str(p.get('ExecutablePath', ''))).lower()
           and 'win7-style-task-manager-restorer\\s-1-' in os.path.normpath(str(p.get('ExecutablePath', ''))).lower()]
    own_pids = {int(p['ProcessId']) for p in own}
    matching_windows = [w for w in visible if w.get('pid') in own_pids]
    result = {'name': name, 'expect': 'mod executable running with a visible window',
              'ok': bool(own and matching_windows), 'skipped': False,
              'processes': found, 'classic_processes': own, 'classic_windows': matching_windows,
              'scope': 'Windows Server hosted runner; not a Win10 shortcut or UAC test'}
    if step.get('navigate') and result['ok']:
        fixture = subprocess.run([os.path.join(os.path.dirname(__file__), 'security-fixture.exe')], capture_output=True, text=True, timeout=90)
        with open(os.path.join(results_dir, 'security-fixture.txt'), 'w', encoding='utf-8') as f:
            f.write(fixture.stdout + fixture.stderr)
        result['security_fixture'] = {'ok': fixture.returncode == 0, 'exit_code': fixture.returncode}
        resource_fixture = subprocess.run([os.path.join(os.path.dirname(__file__), 'resource-security-fixture.exe'), str(own[0]['ExecutablePath'])], capture_output=True, text=True, timeout=90)
        with open(os.path.join(results_dir, 'resource-security-fixture.txt'), 'w', encoding='utf-8') as f:
            f.write(resource_fixture.stdout + resource_fixture.stderr)
        result['resource_security_fixture'] = {'ok': resource_fixture.returncode == 0, 'exit_code': resource_fixture.returncode}
        from taskmgr_navigation import navigate
        result['navigation'] = navigate(int(own[0]['ProcessId']), screenshot, results_dir)
        layout = subprocess.Popen([os.path.join(os.path.dirname(__file__), 'layout-fixture.exe')], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
        layout_lines = []
        for line in layout.stdout:
            layout_lines.append(line)
            if line.startswith('FONT_SCALE '):
                scale = line.split()[1]
                time.sleep(.3)
                screenshot(os.path.join(results_dir, 'italian-layout-font-scale-' + scale + '.png'))
        layout.wait(timeout=30)
        with open(os.path.join(results_dir, 'layout-fixture.txt'), 'w', encoding='utf-8') as f:
            f.write(''.join(layout_lines))
        result['layout_fixture'] = {'ok': layout.returncode == 0, 'exit_code': layout.returncode}
        result['ok'] = result['ok'] and result['navigation']['ok'] and result['security_fixture']['ok'] and result['resource_security_fixture']['ok'] and result['layout_fixture']['ok']
    if launch.poll() is not None:
        out, err = launch.communicate()
        result.update(launcher_exit=launch.returncode, launcher_stdout=out, launcher_stderr=err)
    screenshot(os.path.join(results_dir, name + '.png'))
    with open(os.path.join(results_dir, name + '.json'), 'w', encoding='utf-8') as f:
        json.dump(result, f, indent=2)
    print('[TASKMGR-PROBE] ' + json.dumps(result), flush=True)
    return result
