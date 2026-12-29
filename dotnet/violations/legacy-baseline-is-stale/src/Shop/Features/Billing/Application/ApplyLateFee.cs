using Shop.Features.Billing.Domain;

namespace Shop.Features.Billing.Application;

public class ApplyLateFee(IInvoiceRepository invoices)
{
    public void Handle(Invoice invoice, int daysLate) =>
        invoices.Save(invoice with { Amount = invoice.Amount + Math.Max(0, daysLate) * 0.50m });
}
