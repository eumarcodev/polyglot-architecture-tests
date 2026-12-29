using Shop.Features.Billing.Application;
using Shop.Features.Billing.Domain;

namespace Shop.Features.Billing.Infrastructure;

public class InMemoryInvoiceRepository : IInvoiceRepository
{
    private readonly Dictionary<Guid, Invoice> _invoices = [];

    public void Save(Invoice invoice) => _invoices[invoice.OrderId] = invoice;

    public Invoice? FindByOrder(Guid orderId) => _invoices.GetValueOrDefault(orderId);
}
