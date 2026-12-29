using Shop.Features.Billing.Domain;
using Shop.Features.Orders.Domain;

namespace Shop.Features.Billing.Application;

public static class InvoiceFromOrder
{
    public static Invoice Create(Order order) => new(order.Id, order.Total);
}
