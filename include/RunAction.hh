//این فایل شناسنامه کلاس ما است
//محافظ‌های فراخوانی (Include Guards) برای جلوگیری از چندبار خوانده شدن فایل توسط کامپایلر.

#ifndef RunAction_h
#define RunAction_h 1

//خط اول، کلاس پایه و استاندارد Geant4 برای مدیریت Run را فراخوانی می‌کند. خط دوم (globals.hh) شامل متغیرهای پایه و سراسری Geant4 (مثل G4double برای اعداد اعشاری و G4int برای اعداد صحیح) است که در سراسر برنامه کاربرد دارند.
#include "G4UserRunAction.hh"
#include "globals.hh"


//تعریف فضای نام B1 و ساخت کلاس RunAction که از G4UserRunAction ارث‌بری می‌کند.
namespace B1
{
//تعریف سازنده (Constructor) و مخرب (Destructor) پیش‌فرض کلاس.
class RunAction : public G4UserRunAction
{
  public:
    RunAction();
    virtual ~RunAction() = default;

//این دو تابع، مهم‌ترین توابع این کلاس هستند.
//تابع BeginOfRunAction دقیقاً در لحظه شروع یک Run (قبل از شلیک اولین ذره) اجرا می‌شود.
//تابع EndOfRunAction در لحظه پایان Run (بعد از تمام شدن کار همه ذرات) اجرا می‌شود. کلمه virtual نشان می‌دهد که ما در حال بازنویسی توابع هسته Geant4 هستیم.
    virtual void BeginOfRunAction(const G4Run*);
    virtual void EndOfRunAction(const G4Run*);

//یک تابع اختصاصی به نام AddEnergy تعریف شده است که یک عدد اعشاری (G4double) به نام edep (انرژی رسوب‌شده یا Energy Deposition) را می‌گیرد.
    void AddEnergy(G4double edep);

//===================== اضافه شده =====================
void AddAirEdep(G4double edep);
void AddCathodeEdep(G4double edep);
void AddGainEdep(G4double edep);
void AddBulkEdep(G4double edep);
void AddSubstrateEdep(G4double edep);
//=====================================================

  private:
//===================== اضافه شده =====================
G4double fAirEdep = 0.;
G4double fCathodeEdep = 0.;
G4double fGainEdep = 0.;
G4double fBulkEdep = 0.;
G4double fSubstrateEdep = 0.;
//=====================================================
};

}

#endif
