param(
    [string]$BuildDir = "C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\igi2-decomp\build\android",
    [string]$SourceDir = "C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\igi2-decomp"
)

$ErrorActionPreference = "Stop"

$SdkDir = "C:\Users\R\AppData\Local\Android\Sdk"
$BuildToolsDir = "$SdkDir\build-tools\35.0.0"
$PlatformJar = "$SdkDir\platforms\android-35\android.jar"
$Keytool = "C:\Program Files\Eclipse Adoptium\jdk-17.0.21.9-hotspot\bin\keytool.exe"

$Aapt = "$BuildToolsDir\aapt.exe"
$Zipalign = "$BuildToolsDir\zipalign.exe"
$Apksigner = "$BuildToolsDir\apksigner.bat"

$Manifest = "$SourceDir\android\AndroidManifest.xml"
$SoFile = "$BuildDir\libigi2.so"
$Keystore = "$BuildDir\debug.keystore"
$ApkStaging = "$BuildDir\apk_staging"
$UnalignedApk = "$BuildDir\igi2_unaligned.apk"
$AlignedApk = "$BuildDir\igi2_aligned.apk"
$FinalApk = "$BuildDir\igi2.apk"

if (-not (Test-Path $SoFile)) {
    throw "libigi2.so not found at $SoFile"
}

# Ensure keystore exists
if (-not (Test-Path $Keystore)) {
    Write-Host "Generating debug keystore at $Keystore..."
    & $Keytool -genkeypair -v -keystore $Keystore -alias androiddebugkey -keypass android -storepass android -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=Android Debug,O=Android,C=US"
}

# Prepare staging dir for libigi2.so
if (Test-Path $ApkStaging) { Remove-Item -Recurse -Force $ApkStaging }
New-Item -ItemType Directory -Force -Path "$ApkStaging\lib\arm64-v8a" | Out-Null
Copy-Item -Force $SoFile "$ApkStaging\lib\arm64-v8a\libigi2.so"

# Package base APK
if (Test-Path $UnalignedApk) { Remove-Item -Force $UnalignedApk }
if (Test-Path $AlignedApk) { Remove-Item -Force $AlignedApk }
if (Test-Path $FinalApk) { Remove-Item -Force $FinalApk }

Write-Host "Packaging base APK with aapt..."
& $Aapt package -F $UnalignedApk -M $Manifest -I $PlatformJar -f

Write-Host "Adding lib/arm64-v8a/libigi2.so to APK..."
Push-Location $ApkStaging
& $Aapt add $UnalignedApk lib/arm64-v8a/libigi2.so
Pop-Location

Write-Host "Aligning APK with zipalign..."
& $Zipalign -v -p 4 $UnalignedApk $AlignedApk

Write-Host "Signing APK with apksigner..."
& $Apksigner sign --ks $Keystore --ks-pass pass:android --ks-key-alias androiddebugkey --key-pass pass:android --out $FinalApk $AlignedApk

Write-Host "Verifying APK..."
& $Apksigner verify --verbose $FinalApk

# Clean up intermediate staging files
if (Test-Path $ApkStaging) { Remove-Item -Recurse -Force $ApkStaging }
if (Test-Path $UnalignedApk) { Remove-Item -Force $UnalignedApk }
if (Test-Path $AlignedApk) { Remove-Item -Force $AlignedApk }

$apkItem = Get-Item $FinalApk
Write-Host "Successfully generated APK: $($apkItem.FullName) ($($apkItem.Length) bytes)"
