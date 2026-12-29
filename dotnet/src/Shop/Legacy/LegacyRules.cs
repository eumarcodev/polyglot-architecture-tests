namespace Shop.Legacy;

public static class PriceCalculator
{
    public static decimal UnitPrice(string sku) => sku == "BOOK" ? 30m : 10m;
}

public static class TaxTable
{
    public static decimal AddTax(decimal amount) => amount * 1.10m;
}

public static class LateFeeRules
{
    public static decimal Fee(int daysLate) => Math.Max(0, daysLate) * 0.50m;
}
