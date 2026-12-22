[CmdletBinding()]
param(
    [ValidateSet("1k","2k","4k","8k")]
    [string]$Resolution = "2k",
    [string]$OutputRoot = ""
)

$ErrorActionPreference = "Stop"
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12

$ProjectRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
if ([string]::IsNullOrWhiteSpace($OutputRoot)) {
    $OutputRoot = Join-Path $ProjectRoot "ExternalAssets\PolyHaven"
}
$OutputRoot = [IO.Path]::GetFullPath($OutputRoot)
New-Item -ItemType Directory -Force -Path $OutputRoot | Out-Null

# Poly Haven requests require a descriptive, project-specific User-Agent.
$UserAgent = "BLACKVAULTAssetPrep/1.0 (https://github.com/amo-e1/black-vault; Unreal Engine game project)"
$Headers = @{ "User-Agent" = $UserAgent; "Accept" = "application/json" }

$Assets = @(
    @{ Id = "namaqualand_cliff_01"; Name = "Namaqualand Cliff 01"; Page = "https://polyhaven.com/a/namaqualand_cliff_01" },
    @{ Id = "namaqualand_cliff_02"; Name = "Namaqualand Cliff 02"; Page = "https://polyhaven.com/a/namaqualand_cliff_02" },
    @{ Id = "namaqualand_boulder_03"; Name = "Namaqualand Boulder 03"; Page = "https://polyhaven.com/a/namaqualand_boulder_03" }
)

$TextureAssets = @(
    @{ Id = "gravel_road"; Name = "Gravel Road"; Page = "https://polyhaven.com/a/gravel_road" },
    @{ Id = "sand_01"; Name = "Sand 01"; Page = "https://polyhaven.com/a/sand_01" }
)

function Get-JsonProperty {
    param([object]$Object, [string]$Name)
    if ($null -eq $Object) { return $null }
    $Property = $Object.PSObject.Properties[$Name]
    if ($null -eq $Property) { return $null }
    return $Property.Value
}

function Get-FbxEntry {
    param([object]$FileTree, [string]$RequestedResolution)

    $FbxNode = Get-JsonProperty -Object $FileTree -Name "fbx"
    if ($null -eq $FbxNode) { throw "This asset does not expose an FBX file." }

    $TryResolutions = @($RequestedResolution, "1k", "2k", "4k", "8k") | Select-Object -Unique
    foreach ($Candidate in $TryResolutions) {
        $ResolutionNode = Get-JsonProperty -Object $FbxNode -Name $Candidate
        $Entry = Get-JsonProperty -Object $ResolutionNode -Name "fbx"
        $Url = [string](Get-JsonProperty -Object $Entry -Name "url")
        if (-not [string]::IsNullOrWhiteSpace($Url)) {
            return [pscustomobject]@{ Resolution = $Candidate; Entry = $Entry }
        }
    }
    throw "No FBX file was listed in the available resolutions."
}


function Get-TextureMapEntry {
    param([object]$FileTree, [string[]]$Aliases, [string]$RequestedResolution)

    $MapNode = $null
    foreach ($Property in $FileTree.PSObject.Properties) {
        $NormalizedName = $Property.Name.ToLowerInvariant() -replace "[^a-z0-9]", ""
        if ($Aliases -contains $NormalizedName) {
            $MapNode = $Property.Value
            break
        }
    }
    if ($null -eq $MapNode) { return $null }

    $TryResolutions = @($RequestedResolution, "1k", "2k", "4k", "8k") | Select-Object -Unique
    foreach ($Candidate in $TryResolutions) {
        $ResolutionNode = Get-JsonProperty -Object $MapNode -Name $Candidate
        foreach ($Format in @("jpg", "png", "exr")) {
            $Entry = Get-JsonProperty -Object $ResolutionNode -Name $Format
            $Url = [string](Get-JsonProperty -Object $Entry -Name "url")
            if (-not [string]::IsNullOrWhiteSpace($Url)) {
                return [pscustomobject]@{ Resolution = $Candidate; Format = $Format; Entry = $Entry }
            }
        }
    }
    return $null
}

function Resolve-SafePath {
    param([string]$Root, [string]$RelativePath)

    $CleanRelative = $RelativePath.TrimStart([char[]]@("/", "\"))
    $CleanRelative = $CleanRelative.Replace("/", [IO.Path]::DirectorySeparatorChar)
    $RootFull = [IO.Path]::GetFullPath($Root).TrimEnd([IO.Path]::DirectorySeparatorChar) + [IO.Path]::DirectorySeparatorChar
    $TargetFull = [IO.Path]::GetFullPath((Join-Path $RootFull $CleanRelative))
    if (-not $TargetFull.StartsWith($RootFull, [StringComparison]::OrdinalIgnoreCase)) {
        throw "Rejected an unsafe file path supplied by the asset API: $RelativePath"
    }
    return $TargetFull
}

function Invoke-Download {
    param([string]$Url, [string]$Destination, [string]$ExpectedMd5 = "")

    New-Item -ItemType Directory -Force -Path (Split-Path -Parent $Destination) | Out-Null
    for ($Attempt = 1; $Attempt -le 3; $Attempt++) {
        try {
            Invoke-WebRequest -Uri $Url -Headers $Headers -OutFile $Destination -UseBasicParsing
            if (-not (Test-Path $Destination)) { throw "Download did not create a file." }
            $Length = (Get-Item $Destination).Length
            if ($Length -le 0) { throw "Downloaded file is empty." }
            if (-not [string]::IsNullOrWhiteSpace($ExpectedMd5)) {
                $ActualMd5 = (Get-FileHash -Path $Destination -Algorithm MD5).Hash
                if ($ActualMd5 -ne $ExpectedMd5) {
                    Remove-Item -LiteralPath $Destination -Force
                    throw "MD5 mismatch for $Destination (expected $ExpectedMd5, received $ActualMd5)."
                }
            }
            return [int64]$Length
        }
        catch {
            if ($Attempt -eq 3) { throw }
            Start-Sleep -Seconds (2 * $Attempt)
        }
    }
}

$TotalBytes = [int64]0
$Manifest = New-Object System.Collections.Generic.List[string]
$Manifest.Add("BLACK VAULT - POLY HAVEN ASSET MANIFEST")
$Manifest.Add("Downloaded UTC: $([DateTime]::UtcNow.ToString('u'))")
$Manifest.Add("Requested resolution: $Resolution")
$Manifest.Add("License: CC0 1.0 Universal; re-check the source page before redistribution.")
$Manifest.Add("Credit: Poly Haven and its contributing artists for CC0 rock/cliff assets.")
$Manifest.Add("")

foreach ($Asset in $Assets) {
    Write-Host "Inspecting $($Asset.Name)..." -ForegroundColor Cyan
    $FileTree = Invoke-RestMethod -Uri "https://api.polyhaven.com/files/$($Asset.Id)" -Headers $Headers -Method Get
    $Selected = Get-FbxEntry -FileTree $FileTree -RequestedResolution $Resolution
    $FbxEntry = $Selected.Entry

    $AssetRoot = Join-Path $OutputRoot $Asset.Id
    New-Item -ItemType Directory -Force -Path $AssetRoot | Out-Null
    $FbxPath = Join-Path $AssetRoot "$($Asset.Id).fbx"
    $FbxMd5 = [string](Get-JsonProperty -Object $FbxEntry -Name "md5")
    $FbxBytes = Invoke-Download -Url ([string]$FbxEntry.url) -Destination $FbxPath -ExpectedMd5 $FbxMd5
    $TotalBytes += $FbxBytes

    $Manifest.Add("Asset: $($Asset.Name)")
    $Manifest.Add("ID: $($Asset.Id)")
    $Manifest.Add("Source: $($Asset.Page)")
    $Manifest.Add("Format: FBX")
    $Manifest.Add("Resolution selected: $($Selected.Resolution)")
    $Manifest.Add("Main file: $($Asset.Id).fbx")
    $Manifest.Add("FBX bytes: $FbxBytes")
    Write-Host ("  FBX {0}: {1:N1} MB" -f $Selected.Resolution, ($FbxBytes / 1MB))

    # FBX texture dependencies are stored in the API's include map. Preserve their relative paths.
    $Include = Get-JsonProperty -Object $FbxEntry -Name "include"
    if ($null -ne $Include) {
        foreach ($IncludeProperty in $Include.PSObject.Properties) {
            $RelativePath = [string]$IncludeProperty.Name
            $IncludedUrl = [string](Get-JsonProperty -Object $IncludeProperty.Value -Name "url")
            if ([string]::IsNullOrWhiteSpace($IncludedUrl)) { continue }

            $SafeDestination = Resolve-SafePath -Root $AssetRoot -RelativePath $RelativePath
            $IncludedMd5 = [string](Get-JsonProperty -Object $IncludeProperty.Value -Name "md5")
            $IncludedBytes = Invoke-Download -Url $IncludedUrl -Destination $SafeDestination -ExpectedMd5 $IncludedMd5
            $TotalBytes += $IncludedBytes
            $Manifest.Add("Dependency: $RelativePath ($IncludedBytes bytes)")
        }
    }

    $Manifest.Add("")
    $Manifest | Out-File -FilePath (Join-Path $AssetRoot "POLYHAVEN_CREDITS.txt") -Encoding utf8
}



# Download CC0 PBR textures used by the exterior desert apron and access road.
$TextureMaps = @(
    @{ Name = "diffuse"; Aliases = @("diffuse", "diff", "color", "col"); Required = $true },
    @{ Name = "normal"; Aliases = @("nordx", "normaldx"); Required = $true },
    @{ Name = "roughness"; Aliases = @("rough", "roughness"); Required = $true },
    @{ Name = "ao"; Aliases = @("ao", "ambientocclusion"); Required = $false }
)

foreach ($Asset in $TextureAssets) {
    Write-Host "Inspecting PBR texture: $($Asset.Name)..." -ForegroundColor Cyan
    $FileTree = Invoke-RestMethod -Uri "https://api.polyhaven.com/files/$($Asset.Id)" -Headers $Headers -Method Get
    $AssetRoot = Join-Path $OutputRoot $Asset.Id
    New-Item -ItemType Directory -Force -Path $AssetRoot | Out-Null
    $Manifest.Add("PBR texture: $($Asset.Name)")
    $Manifest.Add("ID: $($Asset.Id)")
    $Manifest.Add("Source: $($Asset.Page)")
    $Manifest.Add("License: CC0 1.0 Universal")

    foreach ($Map in $TextureMaps) {
        $Selected = Get-TextureMapEntry -FileTree $FileTree -Aliases $Map.Aliases -RequestedResolution $Resolution
        if ($null -eq $Selected) {
            if ($Map.Required) { throw "Required '$($Map.Name)' map missing for $($Asset.Id)." }
            Write-Warning "Optional map '$($Map.Name)' missing for $($Asset.Id); skipping."
            continue
        }

        $Entry = $Selected.Entry
        $Url = [string](Get-JsonProperty -Object $Entry -Name "url")
        $Md5 = [string](Get-JsonProperty -Object $Entry -Name "md5")
        $Destination = Join-Path $AssetRoot ("{0}_{1}.{2}" -f $Asset.Id, $Map.Name, $Selected.Format)
        $Bytes = Invoke-Download -Url $Url -Destination $Destination -ExpectedMd5 $Md5
        $TotalBytes += $Bytes
        $Manifest.Add("Map: $($Map.Name)")
        $Manifest.Add("Resolution: $($Selected.Resolution)")
        $Manifest.Add("Format: $($Selected.Format)")
        $Manifest.Add("File: $(Split-Path -Leaf $Destination)")
        $Manifest.Add("Bytes: $Bytes")
        Write-Host ("  {0} {1} {2}: {3:N1} MB" -f $Map.Name, $Selected.Resolution, $Selected.Format, ($Bytes / 1MB))
    }

    $Manifest.Add("")
    $Manifest | Out-File -FilePath (Join-Path $AssetRoot "POLYHAVEN_CREDITS.txt") -Encoding utf8
}

$ManifestPath = Join-Path $OutputRoot "POLYHAVEN_CREDITS.txt"
$Manifest | Out-File -FilePath $ManifestPath -Encoding utf8
Write-Host ""
Write-Host ("Poly Haven downloads complete: {0:N1} MB total." -f ($TotalBytes / 1MB)) -ForegroundColor Green
Write-Host "Downloaded source files stay local under ExternalAssets and are excluded from Git."
Write-Host "Next: run Tools\unreal\import_polyhaven_rocks.py inside Unreal Editor."
