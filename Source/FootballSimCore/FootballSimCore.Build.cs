using System;
using System.IO;
using UnrealBuildTool;

public class FootballSimCore : ModuleRules
{
    public FootballSimCore(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        CppStandard = CppStandardVersion.Cpp20;
        bEnableExceptions = true;
        // Keep anonymous-namespace helpers isolated per translation unit.
        bUseUnity = false;

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "UMG",
            "Slate",
            "SlateCore"
        });

        PublicIncludePaths.Add(Path.Combine(ModuleDirectory, "include"));
        PrivateIncludePaths.Add(Path.Combine(ModuleDirectory, "src"));

        // FootballSimCore uses Boost.Multiprecision for bounded exact arithmetic.
        // Point BOOST_INCLUDEDIR at the directory that contains the "boost" folder,
        // or BOOST_ROOT at a Boost installation containing include/boost.
        string BoostInclude = Environment.GetEnvironmentVariable("BOOST_INCLUDEDIR");
        if (String.IsNullOrWhiteSpace(BoostInclude))
        {
            string BoostRoot = Environment.GetEnvironmentVariable("BOOST_ROOT");
            if (!String.IsNullOrWhiteSpace(BoostRoot))
            {
                BoostInclude = Path.Combine(BoostRoot, "include");
            }
        }
        if (String.IsNullOrWhiteSpace(BoostInclude))
        {
            BoostInclude = Path.GetFullPath(Path.Combine(ModuleDirectory, "..", "..", "ThirdParty", "boost", "include"));
        }

        string BoostHeader = Path.Combine(BoostInclude, "boost", "multiprecision", "cpp_int.hpp");
        if (!File.Exists(BoostHeader))
        {
            throw new BuildException(
                "FootballSimCore requires Boost headers (Boost 1.74+). " +
                "Set BOOST_INCLUDEDIR to the directory containing boost/, " +
                "or BOOST_ROOT to a Boost installation, or place headers under ThirdParty/boost/include.");
        }

        PublicIncludePaths.Add(BoostInclude);
    }
}
