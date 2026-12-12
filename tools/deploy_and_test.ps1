$env:ANDROID_USER_HOME = "C:\Users\R\.android"
$env:ADB_VENDOR_KEYS = "C:\Users\R\.android"
$adb = "C:\Users\R\AppData\Local\Android\Sdk\platform-tools\adb.exe"
$apk = "C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\igi2-decomp\build\android\igi2.apk"

Write-Host "--- Waiting for device ---"
& $adb wait-for-device
& $adb devices

Write-Host "--- Installing APK ---"
& $adb install -r $apk

Write-Host "--- Clearing logcat ---"
& $adb logcat -c

Write-Host "--- Starting Activity ---"
& $adb shell am start -n com.innerloop.igi2/android.app.NativeActivity

Start-Sleep -Seconds 4

Write-Host "--- Checking PID ---"
$procId = & $adb shell pidof com.innerloop.igi2
Write-Host "PID of com.innerloop.igi2: $procId"

Write-Host "--- Fetching Logcat ---"
& $adb logcat -d -s IGI2 IGI2-WGPU DEBUG AndroidRuntime
