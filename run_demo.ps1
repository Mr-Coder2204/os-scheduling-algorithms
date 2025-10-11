# PowerShell script to run CPU Scheduling Simulator demo
Write-Host "=== CPU Scheduling Simulator Demo ===" -ForegroundColor Green
Write-Host ""

# Check if executable exists
if (-not (Test-Path "cpu_scheduler.exe")) {
    Write-Host "Compiling simulator..." -ForegroundColor Yellow
    gcc -Wall -Wextra -std=c99 -O2 -o cpu_scheduler.exe cpu_scheduler.c
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Compilation failed!" -ForegroundColor Red
        exit 1
    }
    Write-Host "Compilation successful!" -ForegroundColor Green
    Write-Host ""
}

# Create demo input
$demoInput = @"
1
4
P1
0
5
1
P2
1
3
2
P3
2
8
3
P4
3
6
4
2
8
"@

$demoInput | Out-File -FilePath "demo_input.txt" -Encoding ASCII

Write-Host "Running FCFS algorithm demo..." -ForegroundColor Cyan
Write-Host "Processes: P1(0,5,1), P2(1,3,2), P3(2,8,3), P4(3,6,4)"
Write-Host ""

# Run the simulator
Get-Content "demo_input.txt" | .\cpu_scheduler.exe

Write-Host ""
Write-Host "Demo completed! You can now run the simulator interactively:" -ForegroundColor Green
Write-Host ".\cpu_scheduler.exe" -ForegroundColor Yellow

# Clean up
Remove-Item "demo_input.txt" -ErrorAction SilentlyContinue
