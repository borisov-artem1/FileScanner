#pragma once

// Генерация макросов для экспорта/импорта символов
#if defined(_WIN32) && defined(SCANNER_CORE_EXPORTS)
#define SCANNER_CORE_API __declspec(dllexport)
#elif defined(_WIN32) && defined(SCANNER_CORE_IMPORTS)
#define SCANNER_CORE_API __declspec(dllimport)
#else
#define SCANNER_CORE_API
#endif
