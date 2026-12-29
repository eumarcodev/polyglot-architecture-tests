using Shop.Legacy;

namespace Shop.Features.Orders.Application;

public class QuotePrice
{
    public decimal Handle(string sku) => PriceCalculator.UnitPrice(sku);
}
