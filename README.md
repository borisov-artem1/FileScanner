# File Scanner Utility

Утилита для рекурсивного сканирования файлов в директориях с целью обнаружения вредоносных файлов путем проверки их MD5-хешей из известной базы вредоносных сигнатур.

---

## Синтаксис команды

```bash
./scanner.exe --base <ABSOLUTE_PATH_TO_BASE_CSV> --log <ABSOLUTE_PATH_TO_LOG_FILE> --path <ABSOLUTE_PATH_TO_SCAN_DIRECTORY>
