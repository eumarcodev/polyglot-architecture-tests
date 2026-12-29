using Shop.Features.Billing.Domain;

namespace Shop.Features.Billing.Application;

public interface IInvoiceRepository
{
    void Save(Invoice invoice);

    Invoice? FindByOrder(Guid orderId);
}
