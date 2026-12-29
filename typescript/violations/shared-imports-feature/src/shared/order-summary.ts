import type { Order } from "../features/orders/domain/order";

export type OrderSummary = Pick<Order, "id" | "totalCents">;
