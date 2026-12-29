using System.Reflection;
using System.Text.RegularExpressions;
using NetArchTest.Rules;
using Shop.Shared;
using Xunit;
using ArchResult = NetArchTest.Rules.TestResult;

namespace Shop.Tests;

public class ArchitectureTests
{
    private const string Adapter = "Shop.Features.Orders.Infrastructure.LegacyPricingAdapter";

    private static readonly Assembly App = typeof(OrderPlaced).Assembly;

    private static readonly string[] Features =
    [
        .. App.GetTypes()
            .Select(type => Regex.Match(type.Namespace ?? "", @"^Shop\.Features\.([^.]+)"))
            .Where(match => match.Success)
            .Select(match => match.Groups[1].Value)
            .Distinct(),
    ];

    [Fact]
    public void Domain_is_pure()
    {
        string[] forbidden =
        [
            .. Features.SelectMany(f => new[] { $"Shop.Features.{f}.Application", $"Shop.Features.{f}.Infrastructure" }),
            "Shop.Legacy", "System.Console", "System.IO", "System.Net", "System.Data", "Microsoft",
        ];

        var domain = Select(@"^Shop\.Features\.[^.]+\.Domain(\.|$)");

        AssertNoViolations("domain-is-pure", domain.ShouldNot().HaveDependencyOnAny(forbidden).GetResult());
    }

    [Fact]
    public void Features_are_isolated()
    {
        Assert.True(Features.Length > 1, "Expected at least two features.");

        foreach (var feature in Features)
        {
            string[] others = [.. Features.Where(f => f != feature).Select(f => $"Shop.Features.{f}")];
            var types = Select($@"^Shop\.Features\.{feature}(\.|$)");

            AssertNoViolations("features-are-isolated", types.ShouldNot().HaveDependencyOnAny(others).GetResult());
        }

        var shared = Select(@"^Shop\.Shared(\.|$)");

        AssertNoViolations("features-are-isolated", shared.ShouldNot().HaveDependencyOn("Shop.Features").GetResult());
    }

    [Fact]
    public void Legacy_only_through_adapter()
    {
        var result = Types.InAssembly(App).That().DoNotResideInNamespaceMatching(@"^Shop\.Legacy(\.|$)")
            .ShouldNot().HaveDependencyOn("Shop.Legacy").GetResult();

        // Lambdas and async methods live in nested types; report the type that owns them.
        string[] violations = [.. Failing(result).Select(name => name.Split('+', '/')[0]).Where(name => name != Adapter).Distinct()];
        string[] baseline =
        [
            .. File.ReadLines(Path.Combine(AppContext.BaseDirectory, "legacy-baseline.txt"))
                .Select(line => line.Trim())
                .Where(line => line.Length > 0 && !line.StartsWith('#')),
        ];

        var added = violations.Except(baseline).ToArray();
        var stale = baseline.Except(violations).ToArray();

        Assert.True(added.Length == 0,
            $"ARCH VIOLATION [legacy-only-through-adapter] new: {string.Join(", ", added)}. Go through {Adapter}.");
        Assert.True(stale.Length == 0,
            $"ARCH VIOLATION [legacy-only-through-adapter] stale baseline: {string.Join(", ", stale)}. Remove the line.");
    }

    // NetArchTest passes on an empty selection, so a typo in a pattern would silently disable a rule.
    private static PredicateList Select(string namespacePattern)
    {
        var selection = Types.InAssembly(App).That().ResideInNamespaceMatching(namespacePattern);
        Assert.NotEmpty(selection.GetTypes());
        return selection;
    }

    private static IEnumerable<string> Failing(ArchResult result) => result.FailingTypeNames ?? [];

    private static void AssertNoViolations(string rule, ArchResult result) =>
        Assert.True(result.IsSuccessful, $"ARCH VIOLATION [{rule}] {string.Join(", ", Failing(result))}");
}
