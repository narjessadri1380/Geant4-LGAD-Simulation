//در Geant4 یک "Run" (اجرا) شامل کل فرآیند شبیه‌سازی (از لحظه شلیک اولین ذره تا پایان ردیابی آخرین ذره) است.

//وظیفه اصلی کلاس RunAction، مدیریت فایل‌های خروجی و داده‌ها است. اینجا جایی است که شما به برنامه می‌گویید: "یک فایل اکسل یا ROOT بساز، هیستوگرام‌ها (نمودارها) را آماده کن، داده‌ها را در طول شبیه‌سازی در آن‌ها بریز و در نهایت فایل را ذخیره کن و ببند."


//این فایل حاوی دستورات اصلی است که به Geant4 می‌گوید با فایل‌های خروجی چه کار کند. با توجه به نام لایه‌ها (مثل کاتد، آند، گِین، بادی و FR4)،  این کد برای شبیه‌سازی یک آشکارساز حالت جامد (احتمالاً از نوع LGAD) نوشته شده می باشد.

//فراخوانی کتابخانه‌های مورد نیاز. مهم‌ترین آن‌ها G4AnalysisManager.hh است که ابزار قدرتمند Geant4 برای ساخت هیستوگرام، جدول و فایل‌های خروجی می‌باشد. کتابخانه G4SystemOfUnits.hh نیز برای استفاده از واحدهای فیزیکی (مثل keV یا mm) استفاده می‌شود.
#include "RunAction.hh"

#include "G4Run.hh"
#include "G4SystemOfUnits.hh"
#include "G4AnalysisManager.hh"

namespace B1
{
//در تابع سازنده کلاس، ابتدا یک نمونه از G4AnalysisManager می‌سازیم. در Geant4، مدیر تحلیل (Analysis Manager) به صورت یکتا (Singleton) طراحی شده است؛ یعنی در کل برنامه فقط یک مدیر تحلیل وجود دارد و با دستور Instance() می‌توانیم به آن دسترسی پیدا کنیم.
RunAction::RunAction()
{
    auto analysisManager = G4AnalysisManager::Instance();
//خط اول میزان پرحرفی (Verbose Level) سیستم تحلیل را روی ۱ تنظیم می‌کند (تا پیام‌های خطایابی اولیه را در ترمینال چاپ کند). خط دوم می‌گوید که فرمت پیش‌فرض فایل خروجی، فرمت استاندارد آزمایشگاه سرن یعنی root باشد.
    analysisManager->SetVerboseLevel(1);
    analysisManager->SetDefaultFileType("root");



    // هیستوگرام ۰: کلی
    //با دستور CreateH1 یک هیستوگرام یک‌بعدی (1D Histogram) ساخته می‌شود. پارامترهای آن به این ترتیب هستند:

//"Edep": نام متغیر در فایل.

//"Total Energy": عنوانِ روی نمودار.

//200: تعداد ستون‌ها (Bins) در هیستوگرام.

//0.: کمترین مقدار محور ایکس.

//50.*keV: بیشترین مقدار محور ایکس (تا ۵۰ کیلو الکترون‌ولت).

//نکته: از آنجا که این اولین هیستوگرامی است که می‌سازیم، Geant4 به طور خودکار به آن شناسه 0 (ID = 0) می‌دهد.
    analysisManager->CreateH1("Edep", "Total Energy", 200, 0., 50.*keV);
    
    // هیستوگرام‌های ۱ تا ۸: هر ناحیه
    //در اینجا هیستوگرام‌های مجزایی برای لایه‌های مختلف آشکارساز (کاتد، بادی، منطقه تکثیر یا Gain، زیرلایه و ...) ساخته شده است. این هیستوگرام‌ها به ترتیب شناسه‌های 1، 2، 3 الی 8 را دریافت می‌کنند.
    analysisManager->CreateH1("Edep_Cathode", "Cathode", 200, 0., 50.*keV);
    analysisManager->CreateH1("Edep_Bulk", "Bulk", 200, 0., 50.*keV);
    analysisManager->CreateH1("Edep_Gain", "Gain", 200, 0., 50.*keV);
    analysisManager->CreateH1("Edep_Npp", "Npp", 200, 0., 50.*keV);
    analysisManager->CreateH1("Edep_Substrate", "Substrate", 200, 0., 50.*keV);
    analysisManager->CreateH1("Edep_FR4", "FR4", 200, 0., 50.*keV);
    analysisManager->CreateH1("Edep_Copper", "Copper", 200, 0., 50.*keV);
    analysisManager->CreateH1("Edep_Anode", "Anode", 200, 0., 50.*keV);
}


//در لحظه شروع شبیه‌سازی، برنامه به مدیر تحلیل می‌گوید که فایلی با نام output.root را در هارد دیسک ایجاد کرده و برای نوشتن باز کند.
void RunAction::BeginOfRunAction(const G4Run*)
{
    auto analysisManager = G4AnalysisManager::Instance();
    analysisManager->OpenFile("output.root");
    
    fAirEdep = 0.;
    fCathodeEdep = 0.;
    fGainEdep = 0.;
    fBulkEdep = 0.;
    fSubstrateEdep = 0.;

}


//وقتی شبیه‌سازی میلیاردها ذره تمام شد، این تابع اجرا می‌شود. ابتدا تمام داده‌هایی که در حافظه موقت (RAM) جمع‌آوری شده‌اند با دستور Write() در فایل ریخته می‌شوند. سپس با CloseFile() فایل خروجی به شکل ایمن بسته می‌شود تا خراب نشود.
void RunAction::EndOfRunAction(const G4Run*)
{
    auto analysisManager = G4AnalysisManager::Instance();
    analysisManager->Write();
    G4double total =
    fAirEdep +
    fCathodeEdep +
    fGainEdep +
    fBulkEdep +
    fSubstrateEdep;

if(total > 0.)
{
    G4cout << "\n========== Energy deposition ==========\n";

    G4cout << "Air          : " << 100.*fAirEdep/total << " %" << G4endl;
    G4cout << "Cathode      : " << 100.*fCathodeEdep/total << " %" << G4endl;
    G4cout << "Gain Layer   : " << 100.*fGainEdep/total << " %" << G4endl;
    G4cout << "Bulk Silicon : " << 100.*fBulkEdep/total << " %" << G4endl;
    G4cout << "Substrate    : " << 100.*fSubstrateEdep/total << " %" << G4endl;
}
    analysisManager->CloseFile();
}
//این یک تابع کمکی است که خودتان نوشته‌اید (یا در این مثال نوشته شده).
//هر بار که این تابع صدا زده شود، مقدار انرژی داده شده (edep)
//را داخل هیستوگرام شماره 0 (که همان Total Energy بود) پر می‌کند (FillH1).
void RunAction::AddEnergy(G4double edep)
{
    auto analysisManager = G4AnalysisManager::Instance();
    analysisManager->FillH1(0, edep);
}

//===================== اضافه شده =====================

//جمع انرژی رسوب کرده در هوا
void RunAction::AddAirEdep(G4double edep)
{
    fAirEdep += edep;
}

//جمع انرژی رسوب کرده در کاتد
void RunAction::AddCathodeEdep(G4double edep)
{
    fCathodeEdep += edep;
}

//جمع انرژی رسوب کرده در لایه Gain
void RunAction::AddGainEdep(G4double edep)
{
    fGainEdep += edep;
}

//جمع انرژی رسوب کرده در Bulk
void RunAction::AddBulkEdep(G4double edep)
{
    fBulkEdep += edep;
}

//جمع انرژی رسوب کرده در زیرلایه
void RunAction::AddSubstrateEdep(G4double edep)
{
    fSubstrateEdep += edep;
}

//=====================================================

}   // پایان namespace B1

//خلاصه نکات و نحوه نوشتن کلاس RunAction
//برای نوشتن کلاس RunAction در پروژه‌های خود، همیشه این الگو را در ذهن داشته باشید: تعریف ساختار -> باز کردن -> پر کردن -> نوشتن و بستن.

//چرخه حیات فایل‌های خروجی (File Lifecycle):

//در سازنده کلاس (Constructor): فقط ساختار داده‌ها را تعریف کنید (هیستوگرام‌ها یا ستون‌های جداول Ntuple را با مشخص کردن نام، تعداد ستون‌ها و بازه اعداد Create کنید).

//در BeginOfRunAction: فقط فایل را با نام دلخواه باز (OpenFile) کنید.
//در حین اجرا (توسط سایر کلاس‌ها): داده‌ها در این هیستوگرام‌ها ریخته می‌شوند (Fill).

//در EndOfRunAction: داده‌ها را روی دیسک ذخیره کرده (Write) و فایل را ببندید (CloseFile).

//شناسه‌ها (IDs) در مدیر تحلیل (Analysis Manager):

//وقتی هیستوگرام‌ها را می‌سازید، Geant4 به ترتیب خطوط کد، به آن‌ها شماره (ID) می‌دهد (از ۰ شروع می‌شود). در تمام قسمت‌های دیگر برنامه، برای ریختن داده‌ها داخل این نمودارها، باید از همین IDها استفاده کنید (مثل FillH1(0, edep) یا FillH1(1, edep)). به همین دلیل، ترتیب ساخت نمودارها در سازنده کلاس بسیار مهم است.
