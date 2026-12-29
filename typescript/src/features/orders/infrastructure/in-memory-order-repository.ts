import type { OrderRepository } from "../application/place-order";
import type { Order } from "../domain/order";

export class InMemoryOrderRepository implements OrderRepository {
  private readonly orders = new Map<number, Order>();

  nextId(): number {
    return this.orders.size + 1;
  }

  save(order: Order): void {
    this.orders.set(order.id, order);
  }
}
