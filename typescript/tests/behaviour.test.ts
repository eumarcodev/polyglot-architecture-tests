import { expect, test } from "vitest";

import { issueInvoice } from "../src/features/billing/application/issue-invoice";
import { InMemoryInvoiceRepository } from "../src/features/billing/infrastructure/in-memory-invoice-repository";
import { placeOrder } from "../src/features/orders/application/place-order";
import { InMemoryOrderRepository } from "../src/features/orders/infrastructure/in-memory-order-repository";
import { legacyPricing } from "../src/features/orders/infrastructure/legacy-pricing-adapter";

test("placing an order leads to an invoice", () => {
  const invoices = new InMemoryInvoiceRepository();

  const placed = placeOrder(new InMemoryOrderRepository(), legacyPricing, [{ sku: "BOOK", quantity: 2 }]);
  issueInvoice(invoices, placed);

  expect(invoices.findByOrder(placed.orderId)?.amountCents).toBe(6000);
});
