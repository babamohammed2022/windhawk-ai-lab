$list = New-WinUserLanguageList -Language 'en-US'
$list.Add('en-GB')
Set-WinUserLanguageList -LanguageList $list -Force
Set-WinDefaultInputMethodOverride -InputTip '0809:00000809'
Get-WinUserLanguageList | ForEach-Object { "$($_.LanguageTag): $($_.InputMethodTips -join ',')" }
"default-input-method: $((Get-WinDefaultInputMethodOverride).InputMethodTip)"
