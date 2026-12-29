using Shop.Features.Orders.Application;
using Shop.Features.Orders.Domain;

namespace Shop.Features.Orders.Infrastructure;

public class InMemoryOrderRepository : IOrderRepository
{
    private readonly Dictionary<Guid, Order> _orders = [];

    public void Save(Order order) => _orders[order.Id] = order;
}
