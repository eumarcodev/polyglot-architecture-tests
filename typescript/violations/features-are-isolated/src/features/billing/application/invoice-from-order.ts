import type { Order } from "../../orders/domain/order";
import type { Invoice } from "../domain/invoice";

export function invoiceFromOrder(order: Order): Invoice {
  return { orderId: order.id, amountCents: order.totalCents };
}
