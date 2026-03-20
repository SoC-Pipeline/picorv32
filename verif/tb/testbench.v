`timescale 1 ns / 1 ps

module testbench;
	// Control codes from sim_show.h
	localparam [7:0] RISCV_QUIT   = 8'h00;  // Quit simulation
	localparam [7:0] RISCV_START  = 8'h80;  // Test start
	localparam [7:0] RISCV_FINISH = 8'h81;  // Test complete
	localparam [7:0] RISCV_FAIL   = 8'h82;  // Test fail
	localparam [7:0] RISCV_PASS   = 8'h83;  // Test pass

	reg clk = 1;
	reg resetn = 0;
	wire trap;

	always #5 clk = ~clk;

	initial begin
		repeat (100) @(posedge clk);
		resetn <= 1;
	end

	wire mem_valid;
	wire mem_instr;
	wire mem_ready;
	wire [31:0] mem_addr;
	wire [31:0] mem_wdata;
	wire [3:0] mem_wstrb;
	reg  [31:0] mem_rdata;

	wire mem_la_read;
	wire mem_la_write;
	wire [31:0] mem_la_addr;
	wire [31:0] mem_la_wdata;
	wire [3:0] mem_la_wstrb;

	wire trace_valid;
	wire [35:0] trace_data;

	picorv32 #(
		.BARREL_SHIFTER(1),
		.ENABLE_FAST_MUL(1),
		.ENABLE_DIV(1),
		.COMPRESSED_ISA(1),
		.PROGADDR_RESET('h10000),
		.STACKADDR('h10000),
		.ENABLE_TRACE(1)
	) uut (
		.clk         (clk        ),
		.resetn      (resetn     ),
		.trap        (trap       ),
		.mem_valid   (mem_valid  ),
		.mem_instr   (mem_instr  ),
		.mem_ready   (mem_ready  ),
		.mem_addr    (mem_addr   ),
		.mem_wdata   (mem_wdata  ),
		.mem_wstrb   (mem_wstrb  ),
		.mem_rdata   (mem_rdata  ),
		.mem_la_read (mem_la_read ),
		.mem_la_write(mem_la_write),
		.mem_la_addr (mem_la_addr ),
		.mem_la_wdata(mem_la_wdata),
		.mem_la_wstrb(mem_la_wstrb),
		.trace_valid (trace_valid),
		.trace_data  (trace_data )
	);

	reg [7:0] memory [0:256*1024-1];
	// 加载固件，可通过 +firmware=path 参数指定，默认加载 spike/su 固件
	reg [1023:0] firmware_path;
	initial begin
		if ($value$plusargs("firmware=%s", firmware_path)) begin
			$readmemh(firmware_path, memory);
		end else begin
			$readmemh("../spike/su/build/tb/firmware.vmem", memory);
		end
	end

	assign mem_ready = 1;

	// Task to print control code messages
	task print_code;
		input [7:0] code;
		begin
			case (code)
				RISCV_START:  $display("[RISCV] Test start");
				RISCV_FINISH: $display("[RISCV] Test complete");
				RISCV_FAIL:   $display("[RISCV] TEST FAILED");
				RISCV_PASS:   $display("[RISCV] TEST PASSED");
				default:      $display("[RISCV] Unknown code: 0x%02x", code);
			endcase
		end
	endtask

	always @(posedge clk) begin
		mem_rdata[ 7: 0] <= mem_la_read ? memory[mem_la_addr + 0] : 'bx;
		mem_rdata[15: 8] <= mem_la_read ? memory[mem_la_addr + 1] : 'bx;
		mem_rdata[23:16] <= mem_la_read ? memory[mem_la_addr + 2] : 'bx;
		mem_rdata[31:24] <= mem_la_read ? memory[mem_la_addr + 3] : 'bx;
		if (mem_la_write) begin
			case (mem_la_addr)
				32'h1000_0000: begin
`ifndef TIMING
					// Check for specific control codes or quit code
					case (mem_la_wdata[7:0])
						RISCV_QUIT: begin
							$display("[RISCV] Quit request - terminating simulation");
							#100 $finish;
						end
						RISCV_START, RISCV_FINISH, RISCV_FAIL, RISCV_PASS: begin
							// Valid control code: print status message
							print_code(mem_la_wdata[7:0]);
						end
						default: begin
							// Regular character (including UTF-8): print to terminal
							$write("%c", mem_la_wdata);
						end
					endcase
					$fflush();
`endif
				end
				default: begin
					if (mem_la_wstrb[0]) memory[mem_la_addr + 0] <= mem_la_wdata[ 7: 0];
					if (mem_la_wstrb[1]) memory[mem_la_addr + 1] <= mem_la_wdata[15: 8];
					if (mem_la_wstrb[2]) memory[mem_la_addr + 2] <= mem_la_wdata[23:16];
					if (mem_la_wstrb[3]) memory[mem_la_addr + 3] <= mem_la_wdata[31:24];
				end
			endcase
		end
	end

	reg [1023:0] vcd_path;
	initial begin
		if ($value$plusargs("vcdpath=%s", vcd_path)) begin
			$dumpfile({vcd_path, "/testbench.vcd"});
		end else begin
			$dumpfile("testbench.vcd");
		end
		$dumpvars(0, testbench);
	end

	integer trace_file;
	reg [1023:0] trace_path;

	initial begin
		if ($test$plusargs("trace")) begin
			if ($value$plusargs("vcdpath=%s", trace_path)) begin
				trace_file = $fopen({trace_path, "/testbench.trace"}, "w");
			end else begin
				trace_file = $fopen("testbench.trace", "w");
			end
			repeat (10) @(posedge clk);
			while (!trap) begin
				@(posedge clk);
				if (trace_valid)
					$fwrite(trace_file, "%x\n", trace_data);
			end
			$fclose(trace_file);
			$display("Finished writing testbench.trace.");
		end
	end

	always @(posedge clk) begin
		if (resetn && trap) begin
			repeat (10) @(posedge clk);
			$display("TRAP");
			$finish;
		end
	end

`ifdef TIMING
	initial begin
		repeat (100000) @(posedge clk);
		$finish;
	end
	always @(posedge clk) begin
		if (uut.dbg_next)
			$display("## %-s %d", uut.dbg_ascii_instr ? uut.dbg_ascii_instr : "pcpi", uut.count_cycle);
	end
`endif
endmodule
