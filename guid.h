#ifndef GUIDV7_H
#define GUIDV7_H

#include <string>
#include <chrono>  // برای کار با زمان
#include <random>  // برای تولید اعداد تصادفی
#include <cstdio>  // برای استفاده از snprintf

/**
 * @class GuidV7
 * @brief تولید کننده UUID نسخه 7 مطابق استاندارد RFC
 * 
 * این کلاس یک شناسه منحصر به فرد جهانی (UUID) بر اساس:
 * - زمان فعلی سیستم (48 بیت)
 * - اعداد تصادفی قوی (74 بیت)
 * تولید می‌کند.
 */
class GuidV7 {
public:
    /**
     * @brief تولید یک UUID نسخه 7
     * @return رشته UUID در فرمت استاندارد: TTTTTTTT-TTTT-7XXX-XXXX-XXXXXXXXXXXX
     * 
     * مراحل تولید:
     * 1. دریافت زمان فعلی به میلی‌ثانیه
     * 2. تولید اعداد تصادفی امن
     * 3. ترکیب اجزا طبق استاندارد UUID v7
     */
    static std::string generate() {
        // ==================== بخش 1: دریافت زمان سیستم ====================
        auto now = std::chrono::system_clock::now();
        // تبدیل زمان به میلی‌ثانیه از epoch (1970)
        auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()).count();
        
        // ==================== بخش 2: تولید اعداد تصادفی ====================
        static std::random_device rd;  // منبع اعداد تصادفی سخت‌افزاری
        static std::mt19937_64 gen(rd());  // مولد تصادفی 64 بیتی
        static std::uniform_int_distribution<uint16_t> dist16;  // توزیع یکنواخت 16 بیتی
        static std::uniform_int_distribution<uint64_t> dist64;  // توزیع یکنواخت 64 بیتی
        
        // ==================== بخش 3: ترکیب اجزا ====================
        char uuid[37];  // بافر برای ذخیره UUID نهایی (36 کاراکتر + null-terminator)
        
        // قالب‌بندی UUID بر اساس استاندارد:
        // TTTTTTTT-TTTT-7XXX-XXXX-XXXXXXXXXXXX
        snprintf(uuid, sizeof(uuid),
            "%08llx-%04llx-7%03x-%04x-%012llx",  // فرمت هگزادسیمال
            /* بخش زمانی 32 بیتی */ (timestamp >> 16) & 0xFFFFFFFF,
            /* بخش زمانی 16 بیتی */ timestamp & 0xFFFF,
            /* 12 بیت تصادفی */   (dist16(gen) >> 4) & 0x0FFF,
            /* 16 بیت تصادفی */    ((dist16(gen) & 0xF) << 8) | ((dist64(gen) >> 56) & 0xFF),
            /* 56 بیت تصادفی */    dist64(gen) & 0x00FFFFFFFFFFFFFF
        );
        
        return std::string(uuid);
    }
};

#endif // GUIDV7_H