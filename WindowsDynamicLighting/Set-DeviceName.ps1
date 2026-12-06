Get-PnpDevice | Where-Object { $_.InstanceId -like "USB\VID_03EB&PID_204F*" } | ForEach-Object {
    $regPath = "HKLM:\SYSTEM\CurrentControlSet\Enum\$($_.InstanceId)"
    Set-ItemProperty -Path $regPath -Name "FriendlyName" -Value "Karim's ATmega32U4 60-LED Dynamic Lighting"
}
