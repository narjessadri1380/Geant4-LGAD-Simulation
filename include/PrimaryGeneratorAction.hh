//این فایل شناسنامه کلاس منبع تولید پرتو است و متغیرهایی که برای شلیک نیاز داریم را تعریف می‌کند.
//محافظ‌های فراخوانی (Include Guards) برای جلوگیری از تداخل و چندبار خوانده شدن فایل توسط کامپایلر.
#ifndef B1PrimaryGeneratorAction_h
#define B1PrimaryGeneratorAction_h 1
//خط اول، کلاس پایه و استاندارد Geant4 برای تولید ذرات اولیه را وارد می‌کند. خط دوم، ابزار G4ParticleGun (تفنگ ذرات) را فراخوانی می‌کند که یکی از روش‌های استاندارد Geant4 برای شلیک ذرات است.
#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4ParticleGun.hh"
//ابتدا از "اعلان پیش‌رونده" برای معرفی کلاس G4Event استفاده شده است. سپس کلاس اختصاصی خودمان را تعریف می‌کنیم که از قالب استاندارد تولید ذراتِ Geant4 ارث‌بری می‌کند.
class G4Event;

namespace B1
{

class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction
{
//تعریف سازنده (Constructor) و مخرب (Destructor) کلاس. برخلاف کلاس‌های قبلی، در اینجا برای مخرب از = default استفاده نکرده‌ایم و کلمه override را نوشته‌ایم، چون در فایل اجرایی باید به صورت دستی کدی برای پاک کردن حافظه بنویسیم.
public:
    PrimaryGeneratorAction();
    ~PrimaryGeneratorAction() override;
//این تابع اصلی‌ترین وظیفه این کلاس است. Geant4 در ابتدای هر رویداد (Event)، این تابع را صدا می‌زند تا ذره شلیک شود.
    void GeneratePrimaries(G4Event*) override;
//یک تابع Getter که به سایر کلاس‌ها اجازه می‌دهد تا در صورت نیاز، به اطلاعاتِ تفنگ (مثل اینکه ذره چه انرژی‌ای دارد) دسترسی پیدا کنند.
    const G4ParticleGun* GetParticleGun() const { return fParticleGun; }

//در بخش خصوصی، یک اشاره‌گر (Pointer) برای ابزار تفنگِ ذرات (fParticleGun) تعریف شده و در ابتدا با nullptr خالی نگه داشته شده است. در نهایت کلاس و شرط‌های محافظتی بسته می‌شوند.
private:
    G4ParticleGun* fParticleGun = nullptr;
};

}

#endif
