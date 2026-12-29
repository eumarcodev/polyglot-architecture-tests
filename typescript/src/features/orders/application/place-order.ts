import type { OrderPlaced } from "../../../shared/events";
import type { Order, OrderLine } from "../domain/order";

export interface OrderRepository {
  nextId(): number;
  save(order: Order): void;
}

export interface Pricing {
  unitPriceCents(sku: string): number;
}

export function placeOrder(orders: OrderRepository, pricing: Pricing, lines: readonly OrderLine[]): OrderPlaced {
  const totalCents = lines.reduce((sum, line) => sum + pricing.unitPriceCents(line.sku) * line.quantity, 0);
  const order = { id: orders.nextId(), lines, totalCents };
  orders.save(order);
  return { orderId: order.id, totalCents };
}
