import type { InvoiceRepository } from "../application/issue-invoice";
import type { Invoice } from "../domain/invoice";

export class InMemoryInvoiceRepository implements InvoiceRepository {
  private readonly invoices = new Map<number, Invoice>();

  save(invoice: Invoice): void {
    this.invoices.set(invoice.orderId, invoice);
  }

  findByOrder(orderId: number): Invoice | undefined {
    return this.invoices.get(orderId);
  }
}
