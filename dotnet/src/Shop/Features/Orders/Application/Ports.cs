using Shop.Features.Orders.Domain;

namespace Shop.Features.Orders.Application;

public interface IOrderRepository
{
    void Save(Order order);
}

public interface IPricing
{
    decimal UnitPrice(string sku);
}
