using Shop.Features.Billing.Application;
using Shop.Features.Billing.Infrastructure;
using Shop.Features.Orders.Application;
using Shop.Features.Orders.Domain;
using Shop.Features.Orders.Infrastructure;
using Xunit;

namespace Shop.Tests;

public class BehaviourTests
{
    [Fact]
    public void Placing_an_order_leads_to_an_invoice_with_tax()
    {
        var placeOrder = new PlaceOrder(new InMemoryOrderRepository(), new LegacyPricingAdapter());
        var invoices = new InMemoryInvoiceRepository();

        var placed = placeOrder.Handle([new OrderLine("BOOK", 2)]);
        new IssueInvoice(invoices).Handle(placed);

        Assert.Equal(66m, invoices.FindByOrder(placed.OrderId)?.Amount);
    }
}
