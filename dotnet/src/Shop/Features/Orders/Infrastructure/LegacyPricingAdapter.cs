using Shop.Features.Orders.Application;
using Shop.Legacy;

namespace Shop.Features.Orders.Infrastructure;

public class LegacyPricingAdapter : IPricing
{
    public decimal UnitPrice(string sku) => PriceCalculator.UnitPrice(sku);
}
