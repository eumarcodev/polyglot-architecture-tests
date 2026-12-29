using Shop.Features.Billing.Domain;
using Shop.Legacy;
using Shop.Shared;

namespace Shop.Features.Billing.Application;

public class IssueInvoice(IInvoiceRepository invoices)
{
    public void Handle(OrderPlaced order) =>
        invoices.Save(new Invoice(order.OrderId, TaxTable.AddTax(order.Total)));
}
