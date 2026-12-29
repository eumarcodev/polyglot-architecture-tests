import type { OrderPlaced } from "../../../shared/events";
import type { Invoice } from "../domain/invoice";

export interface InvoiceRepository {
  save(invoice: Invoice): void;
}

export function issueInvoice(invoices: InvoiceRepository, order: OrderPlaced): void {
  invoices.save({ orderId: order.orderId, amountCents: order.totalCents });
}
