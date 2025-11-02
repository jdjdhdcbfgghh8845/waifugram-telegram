# 🚀 Настройка GitHub для WaifuGram

## 📋 Пошаговая инструкция:

### 1. **Создай GitHub репозиторий**
```bash
# Зайди на github.com и создай новый репозиторий
# Название: waifugram-telegram или telegram-waifugram
# Описание: Enhanced Telegram Desktop with deleted messages, visual premium, and spam commands
```

### 2. **Инициализируй Git в проекте**
```bash
cd c:\Users\danil\Downloads\tdesktop
git init
git add .
git commit -m "Initial WaifuGram commit - Added deleted messages, visual premium, and spam command features"
```

### 3. **Подключи к GitHub**
```bash
git remote add origin https://github.com/ТВОЙ_USERNAME/waifugram-telegram.git
git branch -M main
git push -u origin main
```

### 4. **Настрой GitHub Actions**
Файлы уже созданы:
- `.github/workflows/build-waifugram.yml` - автоматическая сборка
- `.github/workflows/release.yml` - создание релизов

### 5. **Создай первый релиз**
```bash
# Создай тег для релиза
git tag v1.0.0
git push origin v1.0.0

# Или через GitHub веб-интерфейс:
# Releases → Create a new release → Tag: v1.0.0
```

## 🔧 **Что происходит автоматически:**

### **При каждом коммите:**
- ✅ Автоматическая сборка для Windows и Linux
- ✅ Проверка компиляции
- ✅ Создание артефактов для скачивания

### **При создании тега (v1.0.0, v1.1.0 и т.д.):**
- ✅ Полная сборка релиза
- ✅ Создание ZIP архива
- ✅ Автоматическая публикация в GitHub Releases
- ✅ Красивое описание с инструкциями

## 📦 **Структура релиза:**

```
WaifuGram-v1.0.0-Windows-x64.zip
├── WaifuGram.exe              # Основное приложение
├── WAIFUGRAM_README.md        # Полная документация
├── WAIFUGRAM_EXAMPLES.md      # Примеры использования
├── INSTALL.md                 # Быстрый старт
└── build_waifugram.bat        # Скрипт для сборки
```

## 🎯 **Быстрые команды:**

### **Создать новый релиз:**
```bash
git tag v1.1.0
git push origin v1.1.0
# Автоматически запустится сборка и создание релиза
```

### **Обновить код и пересобрать:**
```bash
git add .
git commit -m "Added new WaifuGram features"
git push
# Автоматически запустится сборка
```

### **Скачать готовую сборку:**
```
https://github.com/ТВОЙ_USERNAME/waifugram-telegram/releases/latest
```

## ⚡ **GitHub Actions статусы:**

### **Build WaifuGram** (при каждом коммите):
- 🟢 **Успешно** - сборка прошла, можно скачать артефакты
- 🔴 **Ошибка** - проблемы с компиляцией, нужно исправить
- 🟡 **В процессе** - идет сборка (20-40 минут)

### **WaifuGram Release** (при создании тега):
- 🟢 **Успешно** - релиз создан и опубликован
- 🔴 **Ошибка** - проблемы с созданием релиза

## 🔒 **Настройки безопасности:**

### **API ключи уже настроены:**
- `TDESKTOP_API_ID: 94575`
- `TDESKTOP_API_HASH: a3406de8d171bb422bb6ddf3bbd800e2`

### **Если нужны свои ключи:**
1. Получи на https://my.telegram.org/apps
2. Добавь в GitHub Secrets:
   - `TDESKTOP_API_ID`
   - `TDESKTOP_API_HASH`

## 📊 **Мониторинг сборок:**

### **Где смотреть:**
- **Actions tab** - все сборки и их статусы
- **Releases** - готовые релизы для скачивания
- **Issues** - если что-то сломалось

### **Время сборки:**
- **Windows**: ~30-45 минут
- **Linux**: ~20-30 минут
- **Release**: ~35-50 минут

## 🎉 **Готово!**

После настройки у тебя будет:
- ✅ **Автоматическая сборка** при каждом коммите
- ✅ **Готовые релизы** по тегам
- ✅ **Скачиваемые файлы** для пользователей
- ✅ **Красивые release notes** с инструкциями

**Просто пуш код → получай готовые сборки!** 🚀

---

## 🔗 **Полезные ссылки:**
- [GitHub Actions Documentation](https://docs.github.com/en/actions)
- [Telegram Desktop Build Instructions](https://github.com/telegramdesktop/tdesktop/blob/dev/docs/building-cmake.md)
- [Qt Installation Guide](https://doc.qt.io/qt-6/get-and-install-qt.html)
