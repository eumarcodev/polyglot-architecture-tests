using Shop.Features.Orders.Domain;
using Shop.Shared;

namespace Shop.Features.Orders.Application;

public class PlaceOrder(IOrderRepository orders, IPricing pricing)
{
    public OrderPlaced Handle(IReadOnlyList<OrderLine> lines)
    {
        var total = lines.Sum(line => pricing.UnitPrice(line.Sku) * line.Quantity);
        var order = new Order(Guid.NewGuid(), lines, total);
        orders.Save(order);
        return new OrderPlaced(order.Id, order.Total);
    }
}
