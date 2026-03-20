module bus_monitor();

`define DIGITAL_TOP testbench.u0_riscv_platform_demo.u0_digital_top
`define BUSMON     `DIGITAL_TOP.u0_Insight_E21_ECoreIPSubsystem

`define LED_DRIVER_BASE (32'h4FF00000)  //4FF0_0000
`define LED_RETURN_CHAR 16'h0a
`define LED_FINISH      16'h00
//RISCV
`define RISCV_START        16'h80       // "Test start by RISCV";
`define RISCV_FINISH       16'h81       // "Test complete by RISCV";
`define RISCV_FAIL         16'h82       // "Msg code FAIL by RISCV";
`define RISCV_PASS         16'h83       // "Msg code PASS by RISCV";     

//open Memory For CPU Print Messeage storge
parameter ADDR_DEPTH =15;
parameter WORD_DEPTH = (1<<ADDR_DEPTH) ; // Memory depth in K,16bit
reg   [7:0] memory [0:(WORD_DEPTH - 1)]; // Memory register array
reg   [7:0] led_data;

reg   led_valid;
wire  cclk  = `DIGITAL_TOP.cpu_clock;

wire  [7:0]  ext_mem_din =  `BUSMON.sys_port_ahb_0_hwdata[7:0];
always @(posedge cclk) begin
    led_valid <= (`BUSMON.sys_port_ahb_0_haddr == `LED_DRIVER_BASE) 
                 && `BUSMON.sys_port_ahb_0_hwrite 
                 && `BUSMON.sys_port_ahb_0_hsel;
end

// wire  [7:0]  ext_mem_din =  `BUSMON.E31.auto_rational_xing_sourcelzy_out_a_bits1_data[31:0];
// always @(posedge cclk) begin
//     led_valid <= (`BUSMON.E31.auto_rational_xing_sourcelzy_out_a_bits0_address[31:0] == `LED_DRIVER_BASE) 
//                  && `BUSMON.E31.auto_rational_xing_sourcelzy_out_a_valid;
// end
 
integer i;
integer m;
initial begin
    i=0;
    m=0;
end

always @ (negedge cclk)
begin
    if (led_valid)
    begin
        led_data = ext_mem_din[7:0];
        if(ext_mem_din[7]== 1'b1) 
            print_code(ext_mem_din[7:0]);
        else 
            case(ext_mem_din[7:0])
                `LED_RETURN_CHAR: begin  // Nul character check by monitor
                memory[i]  = ext_mem_din[7:0]; 
                i=i+1;
                for(m=0;m<i;m=m+1) begin
                    $write ("%c",memory[m]);
                end
                i=0;
            end
            `LED_FINISH: begin  //$finish test 
            $display ("Terminate detect by bus_monitor - mcu terminating simulation\n");
            #100 $finish;
        end
        default: begin
            memory[i]  = ext_mem_din[7:0]; 
            i=i+1;
        end
    endcase
end
end

task print_code;
    input [7:0] code;

    reg   [8*60:1] message;
    begin
        case (code)
            // RISCV Signal
            `RISCV_START          : message = "Test start by RISCV";
            `RISCV_FINISH         : message = "Test complete by RISCV";
            `RISCV_FAIL           : message = "Msg code FAIL by RISCV";
            `RISCV_PASS           : message = "Msg code PASS by RISCV";     
            default               : message = "Unrecognized message code";
        endcase
        $display ("print_code message: %0s (Msg code %h)", message, code);
    end
endtask

endmodule

