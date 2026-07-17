//این فایل شناسنامه کلاس مدیریت رویداد است و متغیرهایی که در طول یک رویداد نیاز داریم را تعریف می‌کند.
//محافظ‌های فراخوانی (Include Guards) برای جلوگیری از تداخل و چندبار خوانده شدن فایل توسط کامپایلر.
#ifndef B1EventAction_h                                                     
#define B1EventAction_h 1
//خط اول کلاس پایه Geant4 برای مدیریت رویدادها را وارد می‌کند. خط دوم (globals.hh) شامل متغیرهای پایه‌ای مثل G4double است.اگر اینو ننویسی کامپایلر متغیرهای عددی را نمی‌شناخته و خطا می دهد.
#include "G4UserEventAction.hh"
#include "globals.hh"   // ⭐️ مهم‌ترین fix
//به این کار در ++C "اعلان پیش‌رونده" (Forward Declaration) می‌گویند. به جای اینکه کل فایل هدرِ G4Event و RunAction را در اینجا فراخوانی (Include) کنیم، فقط به کامپایلر می‌گوییم: "فعلاً بدان که چنین کلاس‌هایی وجود دارند، جزئیاتشان را بعداً می‌گویم". این کار سرعت کامپایل شدن برنامه را به شدت بالا می‌برد.
class G4Event;

namespace B1
{

class RunAction;
//تعریف کلاس EventAction که از قالب استاندارد Geant4 ارث‌بری می‌کند. در خط بعد، سازنده کلاس تعریف شده است که یک اشاره‌گر (Pointer) از نوع RunAction دریافت می‌کند. مخرب کلاس هم روی حالت پیش‌فرض تنظیم شده است.
class EventAction : public G4UserEventAction
{
public:
    EventAction(RunAction* runAction);
    virtual ~EventAction() = default;
//بازنویسی توابع اصلی. تابع اول در شروع هر شلیک (Event) و تابع دوم در پایان هر شلیک (وقتی تمام ذرات ثانویه متوقف شدند یا از محیط خارج شدند) اجرا می‌شود.
    virtual void BeginOfEventAction(const G4Event*) override;
    virtual void EndOfEventAction(const G4Event*) override;
//یک تابع اختصاصی و درون‌خطی (Inline) که هر بار صدایش بزنید، مقدار انرژی جدید (edep) را به متغیرِ مجموعِ انرژیِ این رویداد (fEdep) اضافه می‌کند.
    void AddEnergy(G4double edep) { fEdep += edep; }

//در بخش خصوصی (Private)، دو متغیر تعریف شده که فقط خودِ این کلاس به آن‌ها دسترسی دارد:1.fRunAction: یک اشاره‌گر برای اینکه آدرس کلاس Run را در خود ذخیره کند (تا بتواند در نهایت اطلاعات را به آن بفرستد).2.fEdep: متغیری که مجموع انرژی رسوب‌شده در یک شلیک منفرد را در خود ذخیره می‌کند. پیش‌فرض آن صفر است.در نهایت کلاس و شرط‌ها بسته می‌شوند.

private:
    RunAction* fRunAction = nullptr;
    G4double fEdep = 0.;
};

}

#endif
