import { writeFileSync } from "node:fs";

import type { Order } from "./order";

export function exportOrder(order: Order): void {
  writeFileSync(`${order.id}.txt`, JSON.stringify(order));
}
