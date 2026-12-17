<?php
declare(strict_types=1);
header('Content-Type: application/json; charset=utf-8');
header('Cache-Control: no-store, no-cache, must-revalidate, max-age=0');
header('Access-Control-Allow-Origin: *');
$playersDir = 'C:/inetpub/wwwroot/public/scriptfiles/Players';
if (!is_dir($playersDir)) { http_response_code(503); echo json_encode(['error'=>'Dados temporariamente indisponíveis']); exit; }
function vbReadIni(string $file): array {
    $data=[];
    foreach (@file($file, FILE_IGNORE_NEW_LINES | FILE_SKIP_EMPTY_LINES) ?: [] as $line) {
        $line=trim($line);
        if ($line==='' || $line[0]===';' || $line[0]==='#' || $line[0]==='[') continue;
        $pos=strpos($line,'=');
        if ($pos===false) continue;
        $key=strtolower(trim(substr($line,0,$pos)));
        $value=trim(trim(substr($line,$pos+1)), " \t\r\n\"");
        $data[$key]=$value;
    }
    return $data;
}
$total=0;
foreach (glob($playersDir . DIRECTORY_SEPARATOR . '*.ini') ?: [] as $file) {
    $data=vbReadIni($file);
    $level=$data['level adm'] ?? $data['padmin'] ?? 0;
    if (is_numeric($level) && (int)$level>0) continue;
    $cash=$data['dinheiro mao'] ?? '0';
    if (is_numeric($cash)) $total+=max(0,(int)$cash);
}
echo json_encode(['total'=>$total], JSON_UNESCAPED_UNICODE);
