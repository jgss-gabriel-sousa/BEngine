param(
    [switch]$Strict
)

$ErrorActionPreference = "Stop"
$repoRoot = Resolve-Path (Join-Path $PSScriptRoot "..\..\..\..")
$issues = 0

Write-Host "=== BEngine Repository Health Check ==="
Write-Host "Workspace: $repoRoot"
Write-Host ""

# 1. Toolchain availability
Write-Host "[1/5] C++ Build Toolchains"
$tools = @("g++", "clang++", "cl", "cmake", "ninja", "mingw32-make")
$foundTools = @()
foreach ($t in $tools) {
    $cmd = Get-Command $t -ErrorAction SilentlyContinue
    if ($cmd) {
        $foundTools += "$t ($($cmd.Source))"
    }
}
if ($foundTools.Count -eq 0) {
    Write-Host "  WARN: No C++ compiler or CMake detected on PATH."
} else {
    foreach ($ft in $foundTools) { Write-Host "  OK: $ft" }
}
Write-Host ""

# 2. Headers containing 'using namespace std;'
Write-Host "[2/5] Header Hygiene ('using namespace std;' in include/)"
$headerFiles = Get-ChildItem -Path (Join-Path $repoRoot "include") -Recurse -Include *.h, *.hpp -ErrorAction SilentlyContinue
$nsHits = @()
foreach ($hf in $headerFiles) {
    $matches = Select-String -Path $hf.FullName -Pattern "using\s+namespace\s+std\s*;"
    foreach ($m in $matches) {
        $rel = $hf.FullName.Substring($repoRoot.Path.Length + 1)
        $nsHits += "${rel}:$($m.LineNumber)"
    }
}
if ($nsHits.Count -eq 0) {
    Write-Host "  OK: No 'using namespace std;' found in headers."
} else {
    $issues += $nsHits.Count
    foreach ($h in $nsHits) { Write-Host "  ISSUE: $h" }
}
Write-Host ""

# 3. Case-sensitive #include "..." verification
Write-Host "[3/5] Case-Sensitive #include Check"
$includeRoot = Join-Path $repoRoot "include"
$includeMap = @{}
foreach ($hf in $headerFiles) {
    $relFromInclude = $hf.FullName.Substring($includeRoot.Length + 1).Replace('\', '/')
    $includeMap[$relFromInclude.ToLowerInvariant()] = $relFromInclude
    $baseName = $hf.Name
    if (-not $includeMap.ContainsKey($baseName.ToLowerInvariant())) {
        $includeMap[$baseName.ToLowerInvariant()] = $baseName
    }
}
$allCodeFiles = Get-ChildItem -Path (Join-Path $repoRoot "include"), (Join-Path $repoRoot "src") -Recurse -Include *.h, *.hpp, *.cpp -ErrorAction SilentlyContinue
$caseMismatches = @()
foreach ($cf in $allCodeFiles) {
    $incMatches = Select-String -Path $cf.FullName -Pattern '^\s*#include\s+"([^"]+)"'
    foreach ($m in $incMatches) {
        $incTarget = $m.Matches[0].Groups[1].Value.Replace('\', '/')
        $lower = $incTarget.ToLowerInvariant()
        if ($includeMap.ContainsKey($lower) -and ($includeMap[$lower] -cne $incTarget)) {
            $rel = $cf.FullName.Substring($repoRoot.Path.Length + 1)
            $caseMismatches += "${rel}:$($m.LineNumber) includes `"$incTarget`" (disk: `"$($includeMap[$lower])`")"
        }
    }
}
if ($caseMismatches.Count -eq 0) {
    Write-Host "  OK: All local #include directives match disk casing."
} else {
    $issues += $caseMismatches.Count
    foreach ($cm in $caseMismatches) { Write-Host "  ISSUE: $cm" }
}
Write-Host ""

# 4. Orphan source files vs build config (BEngine.cbp / CMakeLists.txt)
Write-Host "[4/5] Orphan Source File Check"
$cbpPath = Join-Path $repoRoot "BEngine.cbp"
$cmakePath = Join-Path $repoRoot "CMakeLists.txt"
$buildText = ""
if (Test-Path $cmakePath) {
    $buildText += (Get-Content -Raw $cmakePath)
} elseif (Test-Path $cbpPath) {
    $buildText += (Get-Content -Raw $cbpPath)
}
$srcFiles = Get-ChildItem -Path (Join-Path $repoRoot "src") -Recurse -Filter *.cpp -ErrorAction SilentlyContinue
$orphans = @()
foreach ($sf in $srcFiles) {
    $rel = $sf.FullName.Substring($repoRoot.Path.Length + 1).Replace('\', '/')
    if ($buildText -notmatch [regex]::Escape($rel)) {
        $orphans += $rel
    }
}
if ($orphans.Count -eq 0) {
    Write-Host "  OK: All src/*.cpp files are registered in the active build file."
} else {
    $issues += $orphans.Count
    foreach ($o in $orphans) { Write-Host "  ISSUE (orphan): $o" }
}
Write-Host ""

# 5. Required fallback assets
Write-Host "[5/5] Required Fallback Assets"
$requiredAssets = @(
    "resources/textures/missing.png",
    "resources/textures/icon.png",
    "resources/fonts/arial.ttf",
    "resources/audios/missing.wav"
)
foreach ($asset in $requiredAssets) {
    $full = Join-Path $repoRoot $asset
    if (Test-Path $full) {
        Write-Host "  OK: $asset"
    } else {
        $issues++
        Write-Host "  ISSUE (missing asset): $asset"
    }
}
Write-Host ""
Write-Host "Summary: $issues diagnostic issue(s) detected."

if ($Strict -and $issues -gt 0) {
    exit 1
}
exit 0
