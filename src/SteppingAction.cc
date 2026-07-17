//این کلاس در واقع میکروسکوپ ما در Geant4 است.در حالی که Run کل شبیه‌سازی را مدیریت می‌کند و Event یک شلیک کامل را در بر می‌گیرد، Step کوچک‌ترین واحدِ حرکتِ ذره در محیط است (قدم به قدم). Geant4 در هر قدمی که ذره برمی‌دارد، این کلاس را صدا می‌زند تا بررسی کند چه اتفاقی در این قدم افتاده است.

//در این فایل منطق استخراج اطلاعات از گام‌ها پیاده‌سازی می‌شود.

//: فراخوانی ابزارهای مورد نیاز. ابزارهایی مثل G4Step (اطلاعات گام)، G4Track (مسیر کلی ذره) و G4AnalysisManager (برای نوشتن در هیستوگرام‌ها) در اینجا وارد شده‌اند.
#include "SteppingAction.hh"
#include "EventAction.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4ParticleDefinition.hh"
#include "G4VPhysicalVolume.hh"
#include "G4AnalysisManager.hh"
//===================== اضافه شده =====================
#include "RunAction.hh"
#include "G4RunManager.hh"
//=====================================================
namespace B1
{
//ذخیره آدرس کلاس Event در متغیر داخلیِ fEventAction تا بعداً بتوانیم انرژی را به آن ارسال کنیم.
SteppingAction::SteppingAction(EventAction* eventAction)
: fEventAction(eventAction)
{}
//شروع تابعِ کمکیِ بررسی ناحیه. هر گام در Geant4 یک نقطه شروع (PreStepPoint) و یک نقطه پایان (PostStepPoint) دارد. در اینجا مختصاتِ نقطه شروع گام دریافت می‌شود. اگر به دلیلی این نقطه وجود نداشت (که در حالت عادی بعید است)، مقدار -1 (خطا) برمی‌گردد.
G4int SteppingAction::GetRegionID(const G4Step* step)
{
    //این یک زنجیره استاندارد در Geant4 است. برای اینکه بفهمیم ذره در کدام حجم فیزیکی است، باید از نقطه شروع (preStepPoint) به شیءِ لمس‌شونده (Touchable)، سپس به حجم هندسی (Volume) و در نهایت به نامِ آن حجم (Name) برسیم.
    auto preStepPoint = step->GetPreStepPoint();
    if (!preStepPoint) return -1;
    
    auto touchable = preStepPoint->GetTouchable();
    if (!touchable) return -1;
    
    auto volume = touchable->GetVolume();
    if (!volume) return -1;
    
    G4String volumeName = volume->GetName();
    
    // تطابق با نام‌های هندسه شما
    //در اینجا با استفاده از شرط‌های if، بررسی می‌شود که ذره دقیقاً در کدام لایه است. اگر در کاتد باشد عدد 0، در بادی باشد عدد 1 و الی آخر. اگر نام حجم در این لیست نباشد (مثلاً ذره در محیط خلاء یا World باشد)، مقدار -1 برمی‌گردد که به معنای "نادیده گرفتن" است.
    if (volumeName == "Cathode") return 0;
    else if (volumeName == "Bulk") return 1;
    else if (volumeName == "Gain") return 2;
    else if (volumeName == "Npp") return 3;
    else if (volumeName == "Substrate") return 4;
    else if (volumeName == "FR4") return 5;
    else if (volumeName == "Copper") return 6;
    else if (volumeName == "Anode") return 7;
    
    return -1;
}
//این بخش از تابع اصلی است. در اینجا مسیر ذره (Track) فراخوانی می‌شود و نام آن بررسی می‌گردد. 
//در شبیه‌سازی‌های دزیمتری و آشکارسازها، پرتو گاما (فوتون) انرژی خود را به صورت پیوسته در طول مسیر از دست نمی‌دهد. فوتون‌ها از طریق اثر فوتوالکتریک یا کامپتون، الکترون‌های ثانویه تولید می‌کنند و این الکترون‌ها هستند که انرژی را به صورت پیوسته در ماده جا می‌گذارند (edep). اگر در اینجا فقط گاماها را فیلتر کنیم، به احتمال بسیار زیاد مقدار رسوب انرژی (Energy Deposition) شما در آشکارساز نزدیک به صفر ثبت خواهد شد. برای ثبت صحیحِ انرژی، معمولاً باید این شرط را حذف کنیم تا انرژیِ رسوب‌شده توسط تمام ذرات ثانویه (مخصوصاً الکترون‌ها) محاسبه شود.
void SteppingAction::UserSteppingAction(const G4Step* step)
{
    //auto track = step->GetTrack();

 
//مقدار انرژی جاگذاشته شده (TotalEnergyDeposit) در همین تک قدم خوانده می‌شود. اگر ذره انرژی‌ای جا نگذاشته بود (مثلاً فقط از محیط عبور کرده بود)، پردازش متوقف می‌شود تا سرعت برنامه افت نکند.
    G4double edep = step->GetTotalEnergyDeposit();

    if (edep <= 0.)
        return;

    // هیستوگرام کلی
    //انرژی این قدم، درونِ سطلِ انرژیِ رویداد کل (Event) ریخته می‌شود.
    fEventAction->AddEnergy(edep);
    
    // هیستوگرام ناحیه‌ای
    //حالا تابع کمکی صدا زده می‌شود تا بفهمیم ذره در کدام لایه بوده است. اگر مقدار آن بزرگتر یا مساوی صفر بود (یعنی ذره در آشکارساز است و نه در محیط بیرون)، مدیر تحلیل (G4AnalysisManager) فراخوانی شده و انرژی را درون هیستوگرام مربوطه می‌ریزد. دلیل استفاده از regionID + 1 این است که شناسه 0 در کلاس RunAction برای "انرژی کل" رزرو شده بود، پس هیستوگرام نواحی از عدد 1 شروع می‌شوند.
   G4int regionID = GetRegionID(step);

if (regionID >= 0)
{
    auto analysisManager = G4AnalysisManager::Instance();

    analysisManager->FillH1(regionID + 1, edep);

    auto runAction =
        const_cast<RunAction*>(
            static_cast<const RunAction*>(
                G4RunManager::GetRunManager()->GetUserRunAction()));
                
                
    if(regionID == 0)
        runAction->AddCathodeEdep(edep);

    else if(regionID == 1)
        runAction->AddBulkEdep(edep);

    else if(regionID == 2)
        runAction->AddGainEdep(edep);

    else if(regionID == 4)
    runAction->AddSubstrateEdep(edep);

}

}

}

//خلاصه نکات و نحوه نوشتن کلاس SteppingAction
//۱. بهینه‌سازی و فیلترینگ (کاهش بار پردازشی):
//تابع UserSteppingAction به ازای هر ذره در هر قدم اجرا می‌شود (ممکن است در یک ثانیه ده‌ها میلیون بار صدا زده شود). بنابراین هرگز نباید در این تابع محاسبات سنگین ریاضی، پرینت کردن متن (G4cout) یا باز و بسته کردن فایل انجام بدهیم. همیشه در ابتدای تابع، شرط‌های سریع (مثل چک کردن صفر بودن edep یا ناحیه هندسی) بگذار تا اگر گامِ مربوطه به کارت نیامد، فوراً با دستور return خارج شوی.

//۲. درک زنجیره هندسی (Pre-Step vs Post-Step):
//وقتی ذره‌ای حرکت می‌کند، یک قدم از نقطه A (همان PreStepPoint) به نقطه B (همان PostStepPoint) برداشته است. همیشه برای بررسی اینکه ذره در چه ماده‌ای است، از ویژگی‌های نقطه شروع (PreStepPoint) استفاده می کنیم. نقطه پایانِ یک گام، ممکن است دقیقاً روی مرزِ لایه بعدی بیفتد و باعث خطای تشخیص در هندسه شود.

//۳. فیزیکِ رسوب انرژی (Energy Deposition):
//در Geant4 متغیرِ step->GetTotalEnergyDeposit() به شما می‌گوید ذره در حین حرکت در ماده چقدر انرژی باخته است. برای ثبت صحیح این مقدار در هیستوگرام‌ها (مانند کاری که انجام داده‌اید)، نباید نوع ذرات را به گاما محدود کنیم، زیرا در فیزیکِ تعامل پرتو با ماده، ذرات باردار ثانویه (الکترون‌ها) عامل اصلی این رسوب انرژی هستند.
