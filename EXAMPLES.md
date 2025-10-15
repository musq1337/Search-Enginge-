# Примеры использования Search Engine

## Пример 1: Базовый поиск

### config.json
```json
{
    "config": {
        "name": "SkillboxSearchEngine",
        "version": "0.1",
        "max_responses": 5
    },
    "files": [
        "resources/file001.txt",
        "resources/file002.txt"
    ]
}
```

### Документы
**file001.txt:**
```
london is the capital of great britain
```

**file002.txt:**
```
paris is the capital of france
```

### requests.json
```json
{
    "requests": [
        "london capital",
        "paris france"
    ]
}
```

### Результат (answers.json)
```json
{
    "answers": {
        "request001": {
            "relevance": [
                {
                    "docid": 0,
                    "rank": 1.0
                },
                {
                    "docid": 1,
                    "rank": 0.5
                }
            ],
            "result": "true"
        },
        "request002": {
            "docid": 1,
            "rank": 1.0,
            "result": "true"
        }
    }
}
```

## Пример 2: Поиск без результатов

### requests.json
```json
{
    "requests": [
        "berlin germany"
    ]
}
```

### Результат
```json
{
    "answers": {
        "request001": {
            "result": "false"
        }
    }
}
```

## Пример 3: Многословный поиск

### requests.json
```json
{
    "requests": [
        "capital city country europe"
    ]
}
```

Поисковый движок найдет все документы, содержащие эти слова, и отсортирует по релевантности.

## Расчет релевантности

Для запроса "london capital" в примере выше:

**Документ 0** (file001.txt):
- "london" встречается 1 раз
- "capital" встречается 1 раз
- Абсолютная релевантность = 1 + 1 = 2
- Относительная релевантность = 2 / 2 = 1.0

**Документ 1** (file002.txt):
- "london" не встречается
- "capital" встречается 1 раз
- Абсолютная релевантность = 0 + 1 = 1
- Относительная релевантность = 1 / 2 = 0.5

## Особенности

1. **Регистронезависимый поиск**: "London" и "london" считаются одним словом
2. **Многопоточная индексация**: Документы индексируются параллельно
3. **Ограничение результатов**: Можно настроить через `max_responses` в config.json
4. **Сортировка по релевантности**: Результаты всегда отсортированы по убыванию релевантности
