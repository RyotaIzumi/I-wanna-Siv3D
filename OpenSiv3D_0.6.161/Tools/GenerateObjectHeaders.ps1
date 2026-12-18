$ErrorActionPreference = "Stop"

# プロジェクトのルートフォルダ
$projectRoot = Split-Path -Parent $PSScriptRoot

# AvoidanceManagerフォルダ
$avoidanceRoot = Join-Path $projectRoot "AvoidanceManager"

# Chapterフォルダを取得
$chapters = Get-ChildItem `
    -Path $avoidanceRoot `
    -Directory `
    -Filter "Chapter*"

foreach ($chapter in $chapters) {

    $chapterName = $chapter.Name

    # Chapter5Objectsなどのフォルダ
    $objectFolder = Join-Path `
        $chapter.FullName `
        ($chapterName + "Objects")

    if (-not (Test-Path $objectFolder)) {
        continue
    }

    # 自動生成するヘッダーの出力先
    $outputFile = Join-Path `
        $chapter.FullName `
        ($chapterName + "Objects.generated.h")

    # サブフォルダを含む全ヘッダーを取得
    $headers = Get-ChildItem `
        -Path $objectFolder `
        -Recurse `
        -File `
        -Filter "*.h" |
        Sort-Object FullName

    $lines = @(
        "#pragma once"
        ""
        "// Auto-generated. Do not edit manually."
        ""
    )

    foreach ($header in $headers) {

        # Chapterフォルダからの相対パス
        $relativePath = $header.FullName.Substring(
            $chapter.FullName.Length + 1
        )

        $relativePath = $relativePath.Replace("\", "/")

        $lines += '#include "' + $relativePath + '"'
    }

    $content = ($lines -join "`r`n") + "`r`n"

    # 内容に変更がある場合のみ書き込む
    if (Test-Path $outputFile) {

        $oldContent = [System.IO.File]::ReadAllText(
            $outputFile
        )

        if ($oldContent -eq $content) {
            continue
        }
    }

    # UTF-8 BOMなしで保存
    $encoding = New-Object System.Text.UTF8Encoding($false)

    [System.IO.File]::WriteAllText(
        $outputFile,
        $content,
        $encoding
    )

    Write-Host "Generated: $outputFile"
}