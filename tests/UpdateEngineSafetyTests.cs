using System;
using System.IO;
using System.Reflection;
using System.IO.Compression;
using System.Text;
using DarksidersGenesisUpdater;
internal static class UpdateEngineSafetyTests {
    private static int failures;
    private static void Check(bool ok,string label){if(!ok){failures++;Console.WriteLine("FAIL "+label);}}
    private static void RenderingCases(string folder){
        string mod=Path.Combine(folder,"render-mod.ini"),engine=Path.Combine(folder,"render-engine.ini"),ledger=engine+".DGE-render-owned.json";
        try {
        foreach(Encoding encoding in new[]{new UTF8Encoding(false),(Encoding)Encoding.Unicode}){
            string original="[Core.System]\r\nPaths=keep-me\r\n[SystemSettings]\r\nr.MaxAnisotropy=4\r\nr.Unrelated=42\r\n; préservé\r\n";
            File.WriteAllText(engine,original,encoding);File.WriteAllText(mod,"[RenderQuality]\r\n",encoding);
            byte[] initial=File.ReadAllBytes(engine);
            Check(UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;})==0&&!File.Exists(ledger)&&Convert.ToBase64String(initial)==Convert.ToBase64String(File.ReadAllBytes(engine)),"all Native makes no engine write or ownership file");
            string choices="[RenderQuality]\r\nMaxAnisotropy=16\r\nScreenPercentage=75.5\r\nShadowQuality=5\r\nShadowMaxResolution=2048\r\nShadowDistanceScale=0\r\nViewDistanceScale=1.5\r\nSSRQuality=4\r\n";
            File.WriteAllText(mod,choices,encoding);bool rejected=false;
            try{UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return true;});}catch(InvalidOperationException){rejected=true;}
            Check(rejected&&Convert.ToBase64String(initial)==Convert.ToBase64String(File.ReadAllBytes(engine)),"running game rejects all render changes");
            Check(UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;})==5,"only settings requiring a restart are written after exit");
            string changed=File.ReadAllText(engine,encoding);
            Check(!changed.Contains("r.ScreenPercentage=")&&!changed.Contains("r.SSR.Quality="),"live settings avoid persistent Engine.ini overrides");
            foreach(string value in new[]{"r.MaxAnisotropy=16","r.ShadowQuality=5","r.Shadow.MaxResolution=2048","r.Shadow.DistanceScale=0","r.ViewDistanceScale=1.5","r.Unrelated=42","Paths=keep-me","préservé"})
                Check(changed.Contains(value),"render choices preserve values, names and unrelated UTF8/UTF16 text: "+value);
            Check(Convert.ToBase64String(initial)==Convert.ToBase64String(File.ReadAllBytes(engine+".DGE-render.bak")),"render backup has exact prior engine bytes");
            byte[] stable=File.ReadAllBytes(engine),stableLedger=File.ReadAllBytes(ledger);
            Check(UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;})==0&&Convert.ToBase64String(stable)==Convert.ToBase64String(File.ReadAllBytes(engine))&&Convert.ToBase64String(stableLedger)==Convert.ToBase64String(File.ReadAllBytes(ledger)),"unchanged choices add no writes");
            File.WriteAllText(mod,"[RenderQuality]\r\n",encoding);
            Check(UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;})==5&&!File.Exists(ledger),"Native restores the restart settings and retires ownership");
            string restored=File.ReadAllText(engine,encoding);
            Check(restored.Contains("r.MaxAnisotropy=4")&&!restored.Contains("r.ScreenPercentage=")&&!restored.Contains("r.SSR.Quality=")&&restored.Contains("r.Unrelated=42"),"Native restores old key and removes only originally absent keys");
            File.WriteAllText(engine,restored.Replace("r.MaxAnisotropy=4","r.MaxAnisotropy=4\r\nr.ScreenPercentage=120\r\nr.SSR.Quality=3"),encoding);
            File.WriteAllText(ledger,"{\"r.ScreenPercentage\":[\"95\",\"120\"],\"r.SSR.Quality\":[null,\"4\"]}",new UTF8Encoding(false));
            File.WriteAllText(mod,"[RenderQuality]\r\nScreenPercentage=120\r\nSSRQuality=4\r\n",encoding);
            stable=File.ReadAllBytes(mod);
            Check(UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;})==1&&!File.Exists(ledger),
                "legacy ownership is released even when the live controls stay enabled");
            restored=File.ReadAllText(engine,encoding);
            Check(restored.Contains("r.ScreenPercentage=95")&&restored.Contains("r.SSR.Quality=3")&&Convert.ToBase64String(stable)==Convert.ToBase64String(File.ReadAllBytes(mod)),
                "migration restores old engine values, preserves intervening edits and leaves mod preferences intact");
            File.WriteAllText(mod,"[RenderQuality]\r\nMaxAnisotropy=16\r\n",encoding);UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;});
            File.WriteAllText(engine,File.ReadAllText(engine,encoding).Replace("r.MaxAnisotropy=16","r.MaxAnisotropy=8"),encoding);
            File.WriteAllText(mod,"[RenderQuality]\r\n",encoding);UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;});
            Check(File.ReadAllText(engine,encoding).Contains("r.MaxAnisotropy=8")&&!File.Exists(ledger),"external edit wins during Native restoration");
            foreach(string invalid in new[]{"MaxAnisotropy=17","MaxAnisotropy=0","ShadowQuality=1.5","ScreenPercentage=NaN","SSRQuality=5"}){
                stable=File.ReadAllBytes(engine);File.WriteAllText(mod,"[RenderQuality]\r\n"+invalid+"\r\n",encoding);rejected=false;
                try{UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;});}catch(InvalidDataException){rejected=true;}
                Check(rejected&&!File.Exists(ledger)&&Convert.ToBase64String(stable)==Convert.ToBase64String(File.ReadAllBytes(engine)),"invalid choice causes no partial edit: "+invalid);
            }
            File.WriteAllText(mod,choices,encoding);stable=File.ReadAllBytes(engine);int calls=0;rejected=false;
            try{UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{calls++;return calls==5;});}catch(InvalidOperationException){rejected=true;}
            Check(rejected&&!File.Exists(ledger)&&Convert.ToBase64String(stable)==Convert.ToBase64String(File.ReadAllBytes(engine)),"interrupted multi-key write rolls back bytes and ownership after closure");
            File.WriteAllText(ledger,"{broken",Encoding.UTF8);stable=File.ReadAllBytes(engine);rejected=false;
            try{UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;});}catch{rejected=true;}
            Check(rejected&&Convert.ToBase64String(stable)==Convert.ToBase64String(File.ReadAllBytes(engine)),"corrupt ownership ledger fails closed");File.Delete(ledger);
        }
        }finally{
            foreach(string file in new[]{mod,engine,ledger,ledger+".tmp",engine+".DGE-render.bak"})
                if(File.Exists(file))File.Delete(file);
        }
    }
    private static void HdrCases(string folder){
        string mod=Path.Combine(folder,"hdr-mod.ini"),engine=Path.Combine(folder,"hdr-engine.ini"),ledger=engine+".DGE-render-owned.json";
        try{foreach(Encoding encoding in new[]{new UTF8Encoding(false),(Encoding)Encoding.Unicode}){
            string initial="[SystemSettings]\r\nr.HDR.Display.OutputDevice=1\r\nr.HDR.Display.ColorGamut=1\r\nr.HDR.UI.Level=0.75\r\nr.MaxAnisotropy=8\r\n; preserved\r\n";
            File.WriteAllText(engine,initial,encoding);File.WriteAllText(mod,"[HDR]\r\nOutputMode=-1\r\nUIBrightness=-1\r\n",encoding);
            byte[] original=File.ReadAllBytes(engine);
            Check(UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;})==0&&!File.Exists(ledger)&&Convert.ToBase64String(original)==Convert.ToBase64String(File.ReadAllBytes(engine)),"HDR Native never edits existing engine settings");
            for(int mode=1;mode<=4;mode++){
                bool pq=mode<=2;
                File.WriteAllText(mod,"[HDR]\r\nOutputMode="+mode+"\r\nBackBuffer="+(pq?2:3)+"\r\nUIBrightness=1.5\r\n",encoding);
                Check(UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;})==6,"HDR requests the matching engine buffer and leaves live brightness to the ASI");
                string value=File.ReadAllText(engine,encoding);
                foreach(string expected in new[]{"r.AllowHDR=1","r.HDR.EnableHDROutput=1","r.HDR.Display.OutputDevice="+(pq?0:mode+2),"r.HDR.Display.ColorGamut=0","r.HDR.UI.CompositeMode=1","r.HDR.UI.Level=0.75","r.DefaultBackBufferPixelFormat="+(pq?4:3),"r.MaxAnisotropy=8"})
                    Check(value.Contains(expected),"HDR profile maps exact engine request: "+expected);
                Check(UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;})==0,"unchanged HDR profile is idempotent");
                File.WriteAllText(mod,"[HDR]\r\nOutputMode=-1\r\nUIBrightness=1.5\r\n",encoding);UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;});
                value=File.ReadAllText(engine,encoding);
                Check(!File.Exists(ledger)&&value.Contains("r.HDR.Display.OutputDevice=1")&&value.Contains("r.HDR.Display.ColorGamut=1")&&value.Contains("r.HDR.UI.Level=0.75")&&!value.Contains("r.AllowHDR=")&&!value.Contains("r.HDR.EnableHDROutput=")&&!value.Contains("r.HDR.UI.CompositeMode="),"HDR Native restores previous values and removes only originally absent keys");
            }
            File.WriteAllText(mod,"[HDR]\r\nOutputMode=1\r\nUIBrightness=-1\r\n",encoding);
            Check(UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;})==6&&
                File.ReadAllText(engine,encoding).Contains("r.HDR.UI.CompositeMode=1"),
                "Auto enables the HDR compositor even with a native interface level");
            File.WriteAllText(mod,"[HDR]\r\nOutputMode=-1\r\n",encoding);
            UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;});
            File.WriteAllText(engine,initial.Replace("r.HDR.UI.Level=0.75","r.HDR.UI.Level=1.5"),encoding);
            File.WriteAllText(ledger,"{\"r.HDR.UI.Level\":[\"0.75\",\"1.5\"]}",new UTF8Encoding(false));
            File.WriteAllText(mod,"[HDR]\r\nOutputMode=3\r\nUIBrightness=2\r\nUIComposition=0\r\n",encoding);
            UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;});
            string migrated=File.ReadAllText(engine,encoding);
            Check(migrated.Contains("r.HDR.UI.CompositeMode=0")&&migrated.Contains("r.HDR.UI.Level=0.75")&&
                !File.ReadAllText(ledger).Contains("r.HDR.UI.Level"),"explicit Standard composition wins and migration releases prior brightness");
            File.WriteAllText(mod,"[HDR]\r\nOutputMode=-1\r\n",encoding);
            UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;});
            File.WriteAllText(mod,"[HDR]\r\nOutputMode=1\r\nBackBuffer=1\r\nDXGISignaling=0\r\n",encoding);
            Check(UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;})==4&&
                File.ReadAllText(engine,encoding).Contains("r.HDR.Display.OutputDevice=3")&&
                !File.ReadAllText(engine,encoding).Contains("r.DefaultBackBufferPixelFormat="),
                "HDR10 with native buffer requests PQ and leaves the buffer CVar alone");
            File.WriteAllText(mod,"[HDR]\r\nOutputMode=1\r\nBackBuffer=3\r\n",encoding);
            Check(UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;})==4&&!File.Exists(ledger)&&
                File.ReadAllText(engine,encoding).Contains("r.HDR.Display.OutputDevice=1"),
                "an explicit buffer conflict releases the previous profile");
            File.WriteAllText(mod,"[HDR]\r\nOutputMode=-1\r\n",encoding);UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;});
            File.WriteAllText(mod,"[HDR]\r\nOutputMode=0\r\nUIBrightness=1.5\r\n",encoding);Check(UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;})==4,"explicit SDR requests four output CVars and leaves HUD native");
            Check(File.ReadAllText(engine,encoding).Contains("r.HDR.EnableHDROutput=0")&&File.ReadAllText(engine,encoding).Contains("r.HDR.UI.Level=0.75"),"SDR does not leak the saved optional HDR HUD level");
            File.WriteAllText(mod,"[HDR]\r\nOutputMode=-1\r\n",encoding);UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;});
            foreach(string invalid in new[]{"OutputMode=1\r\nBackBuffer=4","OutputMode=1\r\nBackBuffer=NaN","OutputMode=5","OutputMode=1.5","OutputMode=1\r\nUIBrightness=NaN","OutputMode=1\r\nUIBrightness=5","OutputMode=1\r\nUIComposition=2"}){
                original=File.ReadAllBytes(engine);File.WriteAllText(mod,"[HDR]\r\n"+invalid+"\r\n",encoding);bool rejected=false;
                try{UpdateEngine.ApplyRenderQualityFiles(mod,engine,delegate{return false;});}catch(InvalidDataException){rejected=true;}
                Check(rejected&&!File.Exists(ledger)&&Convert.ToBase64String(original)==Convert.ToBase64String(File.ReadAllBytes(engine)),"invalid HDR preference causes no partial engine edit");
            }
        }}finally{foreach(string file in new[]{mod,engine,ledger,ledger+".tmp",engine+".DGE-render.bak"})if(File.Exists(file))File.Delete(file);}
    }
    private static void GraphicsAdapterCases(string folder){
        string mod=Path.Combine(folder,"gpu-mod.ini"),engine=Path.Combine(folder,"gpu-engine.ini"),backup=engine+".DGE-GPU.bak";
        try {
            foreach(Encoding encoding in new[]{new UTF8Encoding(false),(Encoding)Encoding.Unicode}){
                string cached="[Core.System]\r\nPaths=keep-me\r\n[SystemSettings]\r\nr.GraphicsAdapter=1\r\nr.Unrelated=42\r\n; préservé\r\n";
                File.WriteAllText(mod,"[Meta]\r\nRevision=1\r\n[System]\r\nGraphicsAdapter=2\r\n",encoding);
                File.WriteAllText(engine,cached,encoding);
                byte[] before=File.ReadAllBytes(engine);bool rejected=false;
                try{UpdateEngine.ApplyGraphicsAdapterFiles(mod,engine,delegate{return true;});}catch(InvalidOperationException){rejected=true;}
                Check(rejected&&Convert.ToBase64String(before)==Convert.ToBase64String(File.ReadAllBytes(engine)),"GPU never writes while game runs");
                // Final UE save still contains its old choice. The menu has
                // since selected another value: the helper must read it now.
                File.WriteAllText(mod,"[Meta]\r\nRevision=1\r\n[System]\r\nGraphicsAdapter=3\r\n",encoding);
                File.WriteAllText(engine,cached,encoding);
                Check(UpdateEngine.ApplyGraphicsAdapterFiles(mod,engine,delegate{return false;})==3,"post-exit writer reads latest saved selection");
                string after=File.ReadAllText(engine,encoding);
                Check(after.Contains("r.GraphicsAdapter=3")&&after.Contains("Paths=keep-me")&&after.Contains("r.Unrelated=42")&&after.Contains("préservé"),"engine GPU changes while other UTF8/UTF16 values and comments survive");
                Check(Convert.ToBase64String(before)==Convert.ToBase64String(File.ReadAllBytes(backup)),"backup contains exact final native engine save");
                for(int n=0;n<=4;n++){
                    File.WriteAllText(mod,"[Meta]\r\nRevision=1\r\n[System]\r\nGraphicsAdapter="+n+"\r\n",encoding);
                    Check(UpdateEngine.ApplyGraphicsAdapterFiles(mod,engine,delegate{return false;})==n&&File.ReadAllText(engine,encoding).Contains("r.GraphicsAdapter="+n),"all existing GPU choices reach physical file");
                }
                byte[] kept=File.ReadAllBytes(engine);File.WriteAllText(mod,"[System]\r\nGraphicsAdapter=99\r\n",encoding);rejected=false;
                try{UpdateEngine.ApplyGraphicsAdapterFiles(mod,engine,delegate{return false;});}catch(InvalidDataException){rejected=true;}
                Check(rejected&&Convert.ToBase64String(kept)==Convert.ToBase64String(File.ReadAllBytes(engine)),"invalid selection leaves engine file intact");
                File.WriteAllText(mod,"[Meta]\r\nRevision=1\r\n[System]\r\nGraphicsAdapter=2\r\n",encoding);int checks=0;rejected=false;
                try{UpdateEngine.ApplyGraphicsAdapterFiles(mod,engine,delegate{return ++checks>1;});}catch(InvalidOperationException){rejected=true;}
                Check(rejected&&Convert.ToBase64String(kept)==Convert.ToBase64String(File.ReadAllBytes(engine)),"restart before write cancels pending change");
                checks=0;rejected=false;
                try{UpdateEngine.ApplyGraphicsAdapterFiles(mod,engine,delegate{return ++checks>=3;});}catch(InvalidOperationException){rejected=true;}
                Check(rejected&&Convert.ToBase64String(kept)==Convert.ToBase64String(File.ReadAllBytes(engine)),"restart after backup cancels GPU write without reverting a running game file");
            }
            File.Delete(engine);bool missing=false;
            try{UpdateEngine.ApplyGraphicsAdapterFiles(mod,engine,delegate{return false;});}catch(FileNotFoundException){missing=true;}
            Check(missing&&!File.Exists(engine),"missing Engine.ini is not fabricated");
        }finally{foreach(string file in new[]{mod,engine,backup})if(File.Exists(file))File.Delete(file);}
    }
    private static void PackageCases(string folder){
        string[][] layouts={
            new[]{"dxgi.dll","DarksidersGenesisMod.asi"},
            new[]{"dxgi.dll","DarksidersGenesisMod.asi","DarksidersGenesisMod.ini","README.md"},
            new[]{"dxgi.dll","DarksidersGenesisMod.asi","README.md"},
            new[]{"dxgi.dll"},
            new[]{"dxgi.dll","DarksidersGenesisMod.asi","unexpected.exe"},
            new[]{"dxgi.dll","DarksidersGenesisMod.asi","../escape.txt"},
            new[]{"dxgi.dll","DarksidersGenesisMod.asi","dxgi.dll"},
            new[]{"DXGI.dll","DarksidersGenesisMod.asi"},
            new[]{"dxgi.dll","DarksidersGenesisMod.asi"}
        };
        for(int i=0;i<layouts.Length;i++){
            string zipPath=Path.Combine(folder,"package-"+i+".zip"),stage=Path.Combine(folder,"stage-"+i);
            try{
                using(var zip=ZipFile.Open(zipPath,ZipArchiveMode.Create))foreach(string name in layouts[i]){
                    byte[] data;
                    if(name.EndsWith(".dll",StringComparison.OrdinalIgnoreCase)||name.EndsWith(".asi",StringComparison.Ordinal)){
                        data=new byte[512];data[0]=0x4D;data[1]=0x5A;BitConverter.GetBytes(128).CopyTo(data,0x3C);
                        data[128]=0x50;data[129]=0x45;data[132]=0x64;data[133]=0x86;
                        if(i==8&&name.EndsWith(".asi",StringComparison.Ordinal))data[132]=0x4C;
                    }else data=Encoding.UTF8.GetBytes("legacy-reference-only");
                    using(var output=zip.CreateEntry(name).Open())output.Write(data,0,data.Length);
                }
                bool rejected=false;try{UpdateEngine.Extract(zipPath,stage);}catch(InvalidDataException){rejected=true;}
                Check(rejected==(i>=2),"strict binary/legacy layout, PE and traversal case "+i);
                Check(!File.Exists(Path.Combine(folder,"escape.txt")),"ZIP entries cannot escape staging");
                if(i==0)Check(Directory.GetFiles(stage).Length==2&&!File.Exists(Path.Combine(stage,"DarksidersGenesisMod.ini")),"new ZIP extracts only binaries");
            }finally{
                if(File.Exists(zipPath))File.Delete(zipPath);
                if(Directory.Exists(stage)){foreach(string file in Directory.GetFiles(stage))File.Delete(file);Directory.Delete(stage);}
            }
        }
    }
    private static int Main(){
        string testRoot=Environment.GetEnvironmentVariable("DGE_UPDATER_TEST_ROOT");
        if(!string.IsNullOrEmpty(testRoot))typeof(UpdateEngine).GetField("DataRoot",BindingFlags.NonPublic|BindingFlags.Static)
            .SetValue(null,Path.Combine(testRoot,"updater-state"));
        string folder=Path.Combine(string.IsNullOrEmpty(testRoot)?Path.GetTempPath():testRoot,"DGE-State-Test-"+Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(folder);
        GraphicsAdapterCases(folder);
        RenderingCases(folder);
        HdrCases(folder);
        string state=UpdateEngine.StateFolder(folder);
        string asi=Path.Combine(folder,"DarksidersGenesisMod.asi"),dll=Path.Combine(folder,"dxgi.dll");
        string ini=Path.Combine(folder,"DarksidersGenesisMod.ini");
        string ledger=Path.Combine(state,"installed.txt"),fingerprint=Path.Combine(state,"installed-binaries.sha256");
        string backup=Path.Combine(folder,"verified-backup"),partial=Path.Combine(folder,"partial-backup"),binaryBackup=Path.Combine(folder,"binary-backup");
        string readme=Path.Combine(folder,"README.md");
        try {
            PackageCases(folder);
            File.WriteAllText(asi,"test-asi");File.WriteAllText(dll,"test-dxgi");
            Directory.CreateDirectory(state);
            File.WriteAllText(ledger,"debug|1|39|test|old.zip");
            Check(UpdateEngine.ReadState(folder)=="","legacy ledger cannot trigger automatic downgrade after manual install");
            var save=typeof(UpdateEngine).GetMethod("SaveState",BindingFlags.NonPublic|BindingFlags.Static);
            const string token="debug|1|41|test|current.zip";
            save.Invoke(null,new object[]{folder,token});
            Check(UpdateEngine.ReadState(folder)==token,"matching installed pair retains updater state");
            File.WriteAllText(asi,"manual-new-asi");
            Check(UpdateEngine.ReadState(folder)=="","manual ASI replacement invalidates state");
            File.WriteAllText(asi,"test-asi");
            Check(UpdateEngine.ReadState(folder)==token,"restored pair matches recorded state");
            File.WriteAllText(dll,"manual-new-loader");
            Check(UpdateEngine.ReadState(folder)=="","manual loader replacement invalidates state");
            File.WriteAllText(dll,"test-dxgi");File.WriteAllText(ini,"MenuKey=Insert");
            Check(UpdateEngine.ReadState(folder)==token,"personal INI edits do not invalidate binary version");
            File.Delete(asi);
            Check(UpdateEngine.ReadState(folder)=="","missing installed binary invalidates state");
            File.WriteAllText(asi,"test-asi");File.WriteAllText(readme,"test-readme");
            Directory.CreateDirectory(partial);File.WriteAllText(Path.Combine(partial,"dxgi.dll"),"test-old-loader");
            bool rejected=false;
            try{UpdateEngine.RestoreVerifiedBackup(folder,partial);}catch(InvalidDataException){rejected=true;}
            Check(rejected&&File.ReadAllText(dll)=="test-dxgi"&&File.ReadAllText(asi)=="test-asi",
                "incomplete legacy/failed-copy backup is rejected before either binary changes");
            UpdateEngine.CompleteBackup(folder,backup,new[]{"dxgi.dll","DarksidersGenesisMod.asi","README.md"},token);
            Check(UpdateEngine.VerifyBackup(backup).Count==4,"complete manifest covers every replaced file and the old version token");
            File.WriteAllText(asi,"new-asi");File.WriteAllText(dll,"new-dxgi");File.WriteAllText(ini,"personal-new-binding");
            File.WriteAllText(readme,"personal-readme");
            File.WriteAllText(Path.Combine(backup,"DarksidersGenesisMod.asi"),"corrupt-saved-asi");
            rejected=false;
            try{UpdateEngine.RestoreVerifiedBackup(folder,backup);}catch(InvalidDataException){rejected=true;}
            Check(rejected&&File.ReadAllText(asi)=="new-asi"&&File.ReadAllText(dll)=="new-dxgi"&&UpdateEngine.ReadState(folder)=="",
                "corrupt backup cannot mix pairs or falsely bind an old version");
            File.WriteAllText(Path.Combine(backup,"DarksidersGenesisMod.asi"),"test-asi");
            UpdateEngine.RestoreVerifiedBackup(folder,backup);
            Check(File.ReadAllText(asi)=="test-asi"&&File.ReadAllText(dll)=="test-dxgi"&&UpdateEngine.ReadState(folder)==token,
                "complete verified rollback restores both binaries and the matching version");
            Check(File.ReadAllText(ini)=="personal-new-binding","rollback never touches an existing personal INI");
            Check(File.ReadAllText(readme)=="personal-readme","legacy rollback no longer replaces local documentation");
            UpdateEngine.CompleteBackup(folder,binaryBackup,UpdateEngine.Binaries,token);
            Check(UpdateEngine.VerifyBackup(binaryBackup).Count==3,"new backup covers exactly the binary pair and state");
            File.WriteAllText(asi,"new-again");File.WriteAllText(dll,"new-loader-again");File.Delete(ini);
            UpdateEngine.RestoreVerifiedBackup(folder,binaryBackup);
            Check(File.ReadAllText(asi)=="test-asi"&&File.ReadAllText(dll)=="test-dxgi"&&!File.Exists(ini),"binary-only rollback restores pair without creating an INI");
        }catch(Exception ex){Console.WriteLine(ex);failures++;}
        finally {
            // Remove only this test's known files and now-empty directories; no recursion.
            foreach(string dir in new[]{backup,partial,binaryBackup})if(Directory.Exists(dir)){
                foreach(string file in new[]{"dxgi.dll","DarksidersGenesisMod.asi","README.md","state.txt","backup.complete.json","backup.pending.json"}){
                    string path=Path.Combine(dir,file);if(File.Exists(path))File.Delete(path);
                }
                Directory.Delete(dir);
            }
            foreach(string file in new[]{asi,dll,ini,readme,ledger,fingerprint})if(File.Exists(file))File.Delete(file);
            if(Directory.Exists(folder))Directory.Delete(folder);
            if(Directory.Exists(state))Directory.Delete(state);
        }
        Console.WriteLine("Updater binary state: {0} failures",failures);
        return failures==0?0:1;
    }
}
