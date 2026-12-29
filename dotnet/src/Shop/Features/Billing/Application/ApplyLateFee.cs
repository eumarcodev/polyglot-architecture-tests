using Shop.Features.Billing.Domain;
using Shop.Legacy;

namespace Shop.Features.Billing.Application;

public class ApplyLateFee(IInvoiceRepository invoices)
{
    public void Handle(Invoice invoice, int daysLate) =>
        invoices.Save(invoice with { Amount = invoice.Amount + LateFeeRules.Fee(daysLate) });
}
