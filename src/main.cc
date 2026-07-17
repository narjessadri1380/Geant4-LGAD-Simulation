//شروع شبیه سازی از این فایل است.
//این بخش، مدیران اصلی سیستم Geant4 را وارد برنامه می‌کند. G4RunManager رئیس کل شبیه‌سازی است، G4UImanager و G4UIExecutive برای رابط کاربری و دریافت دستورات متنی استفاده می‌شوند، و G4VisExecutive موتور گرافیکی را برای نمایش محیط سه‌بعدی راه‌اندازی می‌کند.
#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"
#include "G4SystemOfUnits.hh"
//در اینجا فایل‌های هدری که خودتان نوشته بودید (برای ساخت هندسه آشکارساز و تنظیم اکشن‌ها) به برنامه اصلی معرفی می‌شوند.
#include "DetectorConstruction.hh"
#include "ActionInitialization.hh"
//فراخوانی کتابخانه‌های فیزیکی. از آنجایی که ما با پرتو ایکس (فوتون‌ها) و ذرات باردار کار داریم، کتابخانه G4EmStandardPhysics (الکترومغناطیس استاندارد) و G4DecayPhysics (برای واپاشی ذرات) به برنامه وارد شده‌اند.
#include "G4VModularPhysicsList.hh"
#include "G4EmStandardPhysics.hh"
#include "G4DecayPhysics.hh"
//تعریف کلاس قوانین فیزیک (PhysicsList)
//در اینجا یک کلاس کوچک درون خود فایل main.cc ساخته شده است تا قوانین فیزیک را تعیین کند. در تابع سازنده، بسته‌های فیزیک الکترومغناطیس و واپاشی در هسته شبیه‌ساز ثبت (Register) می‌شوند.
class PhysicsList : public G4VModularPhysicsList
{
public:
    PhysicsList()
    {
        RegisterPhysics(new G4EmStandardPhysics());
        RegisterPhysics(new G4DecayPhysics());
    }
//این بخش بسیار مهم است. تابع SetCuts حد آستانه (Cut-off) تولید ذرات ثانویه را مشخص می‌کند. در اینجا تنظیم شده است که اگر گاما، الکترون (e-) یا پوزیترون (e+) ثانویه‌ای تولید شد که انرژی آن آنقدر کم بود که نمی‌توانست حتی 0.01 mm در ماده حرکت کند، Geant4 دیگر مسیر آن را ردیابی نکند و کل انرژی‌اش را در همان نقطه به عنوان رسوب انرژی ثبت کند. این کار سرعت برنامه را به شدت بالا می‌برد.
    void SetCuts() override
    {
        SetCutValue(0.01 * mm, "gamma");
        SetCutValue(0.01 * mm, "e-");
        SetCutValue(0.01 * mm, "e+");
    }
};
//تابع اصلی (main):
//نقطه شروع برنامه. متغیرهای argc و argv برای گرفتن دستورات از طریق خط فرمان (Terminal) استفاده می‌شوند. سپس مدیر کل شبیه‌سازی (G4RunManager) ساخته می‌شود.
int main(int argc, char** argv)
{
    auto runManager = new G4RunManager();
//این سه خط، سه قطعه اصلی پازل را به مدیر کل می‌دهند:

//نقشه ساختمان (هندسه).

//قوانین فیزیک.

//اکشن‌ها و تولید ذره.


    runManager->SetUserInitialization(new B1::DetectorConstruction());
    runManager->SetUserInitialization(new PhysicsList());
    runManager->SetUserInitialization(new B1::ActionInitialization());
//با دستور Initialize()، تمام قطعاتی که در مرحله قبل معرفی کردیم سر هم می‌شوند. سپس رابط کاربری (ui) را فراخوانی می‌کنیم تا آماده گرفتن دستورات شود.
    runManager->Initialize();

    auto ui = G4UImanager::GetUIpointer();

//شرط if (argc == 1) یعنی اگر کاربر برنامه را بدون هیچ فایل کمکی (Macro) باز کرد، آن را در حالت تعاملی و گرافیکی (Interactive Mode) اجرا کن. در این حالت سیستم گرافیکی (G4VisExecutive) روشن شده و یک پنجره محیط کاربری (G4UIExecutive) باز می‌شود.
    if (argc == 1)
    {
        auto visManager = new G4VisExecutive();
        visManager->Initialize();

        auto uiExec = new G4UIExecutive(argc, argv);

        // اجرای vis.mac
        //رابط کاربری به صورت خودکار فایل گرافیکی vis.mac (که معمولاً رنگ‌ها و دوربین را تنظیم می‌کند) اجرا می‌کند. سپس دستور مهم /run/beamOn 10000 به سیستم داده می‌شود تا بلافاصله ۱۰ هزار ذره را شلیک کند.
        ui->ApplyCommand("/control/execute vis.mac");

        // مهم: اگر داخل macro runBeamOn نباشد، اینجا اجرا کن
        ui->ApplyCommand("/run/beamOn 10000");

//با SessionStart()، پنجره گرافیکی باز می‌ماند و منتظر دستورات دستی کاربر می‌شود تا زمانی که شما پنجره را ببندید. بعد از بسته شدن پنجره، حافظه گرافیکی با delete پاک می‌شود.
        uiExec->SessionStart();

        delete uiExec;
        delete visManager;
    }
    //بخش else برای حالت دسته‌ای (Batch Mode) است. اگر شما برنامه را با یک فایل ماکرو در ترمینال اجرا کنید (مثلاً ./myProgram run.mac)، برنامه گرافیک را روشن نمی‌کند، بلکه فقط کدهای داخل آن فایل را در پس‌زمینه با بالاترین سرعت اجرا می‌کند.
    else
    {
        G4String cmd = "/control/execute ";
        ui->ApplyCommand(cmd + argv[1]);
    }

    delete runManager;
    return 0;
}


//خلاصه نکات و نحوه نوشتن فایل main.cc
//۱. سه گام اجباری (The 3 Mandatory Initializations):
//مدیر کل (G4RunManager) برای راه‌اندازی حداقل به سه چیز نیاز دارد که باید با دستور SetUserInitialization به آن داده شوند: هندسه (Detector)، فیزیک (PhysicsList)، و اکشن‌ها (ActionInitialization). جای خالی هیچ‌کدام در Geant4 پذیرفته نیست.

//۲. برش‌های فیزیکی (Production Cuts) به جای انرژی:
//در SetCuts متوجه شدید که به جای "انرژی"، بر اساس "طول (میلی‌متر)" حد تعیین کردیم. این رویکرد انحصاری Geant4 است. به این معنا که "مهم نیست ذره در چه ماده‌ای است، اگر انرژی‌اش آنقدر کم است که نمی‌تواند فلان مقدار میلی‌متر پیش برود، ردیابی‌اش را متوقف کن". این کار باعث می‌شود دقت شبیه‌سازی در مرز بین مواد (مثل مرز نازکِ بین کاتد و سیلیکون در آشکارساز شما) به شدت حفظ شود در حالی که در محیط‌های ضخیم سرعت پردازش بالا بماند.

//۳. دوگانگی گرافیک و پس‌زمینه (Interactive vs. Batch):
//همیشه ساختار if (argc == 1) را در برنامه خود نگه دار. گرافیکِ Geant4 بسیار سنگین است. وقتی در حال خطایابی و تست هستی، برنامه را باز کن تا محیط را ببینی (Interactive). اما وقتی می‌خواهی ۱۰ میلیون ذره را برای دریافت نتایج نهایی در فایل اکسل شلیک کنی، حتماً از طریق فایل ماکرو و بدون باز شدن گرافیک (Batch Mode) این کار را انجام بده تا زمانت صرف پردازش تصاویر نشود.
